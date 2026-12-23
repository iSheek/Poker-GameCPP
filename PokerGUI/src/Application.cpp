/**
 * @file Application.cpp
 * @brief File containing definition of Application class' methods
 */

#include "Application.h"
#include "GUIConstants.h"

#include "ActionFormatter.h"
#include "BettingRules.h"
#include "CardFormatter.h"
#include "GameEndStatusFormatter.h"
#include "SceneObject.h"
#include "ChipStack.h"
#include "CardObject.h"
#include "GUIPlayerChannel.h"
#include "GameApplication.h"
#include "PlayerSlot.h"
#include "ImGuiUtils.h"
#include <concepts>
#include <iostream>
#include <string>


using namespace GUIConstants;

namespace {
    template <typename T> concept StringProducer = requires(T a)
    {
        { a() } -> std::convertible_to<std::string>;
    };

    struct EventVisitor
    {
        std::vector<std::string>& eventLogRef;
        std::optional<ActionRequestEvent>& actionRequestRef;
        std::optional<TableView>& tableViewRef;
        const ResourceManager& resourceManagerRef;
        const std::string& localNicknameRef;
        double& pauseTimeRef;
        ActionHud& actionHudRef;
        std::optional<GameEndStatus>& gameEndStatusRef;

    private: 
        void writeToDebugLog([[maybe_unused]] StringProducer auto&& messageBuilder)
        {
        #ifndef NDEBUG
            eventLogRef.push_back(messageBuilder());
        #endif 
        }
    public:
        void operator()(const TableStateEvent& event)
        {
            writeToDebugLog([&]() {
                std::string toPush{ "TABLESTATE: " };
                toPush += "AMOUNT TO CALL: ";
                toPush += std::to_string(event.tableState.amountToCall);
                toPush += " CURRENT POT: ";
                toPush += std::to_string(event.tableState.currentPot);
                return toPush;
                });

            if (!tableViewRef.has_value())
            {
                tableViewRef.emplace(event.publicPlayersInfo, localNicknameRef, 
                    resourceManagerRef.getTextureRef(TextureNames::CHIP_TEXTURE), resourceManagerRef.getTextureRef(TextureNames::CARDS_ATLAS), resourceManagerRef.getTextureRef(TextureNames::CARD_FRAME));
            }
            tableViewRef.value().update(event.tableState, event.publicPlayersInfo);
        }
        void operator()(const PlayerActionEvent& event)
        {
            writeToDebugLog([&]() {
                std::string toPush{ "PLAYERACTIONEVENT: " };
                toPush += "PLAYER: ";
                toPush += event.playerName + " ";
                toPush += ActionFormatter::getStringFromAction(event.action.actionType);
                toPush += " AMOUNT: ";
                toPush += std::to_string(event.action.amount);
                return toPush;
                });

            if (tableViewRef.has_value())
            {
                tableViewRef.value().setPlayerLastAction(event.playerName, event.action);
            }
        }
        void operator()(const ShowdownEvent& event)
        {
            writeToDebugLog([&]() {
                std::string toPush{ "SHOWDOWN: " };
                toPush += "WINNERS: ";
                for (const auto& t : event.result.potWinners)
                {
                    for (const auto& w : t.winnersNames)
                    {
                        toPush += w;
                        toPush += " ";
                    }
                }
                return toPush;
                });

            if (tableViewRef.has_value())
            {
                if (!event.result.playersHands.empty())
                {
                    pauseTimeRef = Table::SHOWDOWN_PAUSE;
                }
                else pauseTimeRef = Table::NO_SHOWDOWN_PAUSE;
                tableViewRef.value().showPlayersCardsForShowdown(event.result);
                tableViewRef.value().endDeal();
            }
        }
        void operator()(const CommunityCardDealtEvent& event)
        {
            writeToDebugLog([&]() {
                std::string toPush{ "COMMUNITY CARD DEALT: " };
                auto card{ CardFormatter::getCardName(event.card) };
                toPush += card.cardRankStr + " " + card.cardSuitStr;
                return toPush;
                });
        }
        void operator()(const PlayerCardDealtEvent& event)
        {
            writeToDebugLog([&]() {
                std::string toPush{ "PLAYER CARD DEALT: " };
                auto card{ CardFormatter::getCardName(event.card) };
                toPush += card.cardRankStr + " " + card.cardSuitStr;
                return toPush;
                });
        }
        void operator()(const GameEndEvent& event)
        {
            writeToDebugLog([&]() {
                std::string toPush{ "GAME END: " };
                toPush += GameEndStatusFormatter::getStringFromStatus(event.gameEndStatus);
                return toPush;
                });
            gameEndStatusRef.emplace(event.gameEndStatus);
        }
        void operator()(ActionRequestEvent& event)
        {
            writeToDebugLog([&]() {
                std::string toPush{ "YOUR TURN: " };
                toPush += "YOUR CHIPS: " + std::to_string(event.playerState.currentChips);
                toPush += " YOUR CURRENT BET: " + std::to_string(event.playerState.currentBet);
                return toPush;
                });
            if (tableViewRef.has_value())
            {
                tableViewRef.value().setLocalPlayerCards(event.playerState.playersCards);
            }
            actionHudRef.newActionRequest(event);
            actionRequestRef = std::move(event);
        }
    };
}

void Application::processInput()
{
    if (ImGui::GetIO().WantTextInput) return;
#ifndef NDEBUG
    // TODO COMMA CLOSES WINDOW ONLY FOR TESTING
    if (ImGui::IsKeyPressed(ImGuiKey_Comma, false))
    {
        glfwSetWindowShouldClose(appWindow.getWindowPtr(), true);
    }
#endif
    if (ImGui::IsKeyPressed(ImGuiKey_F11, false))
    {
        appWindow.switchScreenMode();
    }

    if (ImGui::IsKeyPressed(ImGuiKey_Escape, false) && currentScreen == Screen::GAME && !gameEndStatus.has_value() && tableView.has_value())
    {
        if (!isPaused)
        {
            pauseMenu.resetToMainTab();
            isPaused = true;
        }
        else
        {
            isPaused = false;
        }
    }

}

void Application::startGame(const GameSettings& gameSettings)
{
    resetGame();
    actionHud.setHasTimeLimit(gameSettings.isMultiplayer);
    localPlayerNick = gameSettings.nickname;
    jThread = std::jthread([this, gameSettings](std::stop_token stopToken) {
        try {
            std::shared_ptr<IPlayerChannel> playerChannel{ std::make_shared<GUIPlayerChannel>(eventQueue, stopToken) };
            GameApplication gameApp{ gameSettings, playerChannel, stopToken };
            GameEndStatus result{};
            if (gameSettings.isMultiplayer)
            {
                result = gameApp.startMultiplayer();
            }
            else
            {
                result = gameApp.startSingleplayer();
            }
            GameEndEvent endEvent
            {
                .gameEndStatus = result
            };
            eventQueue.push(std::move(endEvent));
        }
        catch (const GameTerminationException&) {}
        catch (const std::exception& e)
        {
            std::cerr << e.what() << '\n';
        }
        });
}

void Application::receiveEvent()
{
    std::optional<GameEvent> retrievedEvent{ eventQueue.tryRetrieve() };
    if (!retrievedEvent.has_value())
    {
        return;
    }

    EventVisitor visitor
    {
        .eventLogRef = eventLog,
        .actionRequestRef = actionRequest,
        .tableViewRef = tableView,
        .resourceManagerRef = resourceManager,
        .localNicknameRef = localPlayerNick,
        .pauseTimeRef = pauseTime,
        .actionHudRef = actionHud,
        .gameEndStatusRef = gameEndStatus
    };

    std::visit(visitor, retrievedEvent.value());

}

void Application::renderMenu(const ViewportLayout& layoutInfo)
{
    MenuResult menuResult{ mainMenu.draw(layoutInfo, appWindow.getIsFullScreen()) };
    switch (menuResult.action)
    {
    case MenuResult::Action::EXIT:
        glfwSetWindowShouldClose(appWindow.getWindowPtr(), true);
        break;
    case MenuResult::Action::START:
        lastGameSettings = menuResult.settings;
        startGame(lastGameSettings);
        currentScreen = Screen::GAME;
        break;
    case MenuResult::Action::SET_RESOLUTION:
        assert(menuResult.resolutionMultiplier > 0 && menuResult.resolutionMultiplier <= MAX_RESOLUTION_MULTIPLIER);
        appWindow.setWindowSize(menuResult.resolutionMultiplier * VirtualResolution::WIDTH, menuResult.resolutionMultiplier * VirtualResolution::HEIGHT);
        break;
    case MenuResult::Action::TOGGLE_FULLSCREEN:
        appWindow.switchScreenMode();
        break;
    case MenuResult::Action::NONE:
        break;
    default:
        assert(false);
        break;
    }
}

void Application::renderGame(const ViewportLayout& layoutInfo)
{
    bool isGameFrozen{ isPaused && !lastGameSettings.isMultiplayer };
    if (!isGameFrozen)
    {
        if (pauseTime > 0)
        {
            pauseTime -= deltaTime;
        }
        else
        {
            receiveEvent();
        }
    }

    if (lastGameSettings.isMultiplayer && !tableView.has_value() && !gameEndStatus.has_value())
    {
        drawWaitingForPlayers(layoutInfo);
    }


    if (tableView.has_value())
    {
        tableView.value().drawText(layoutInfo, lastGameSettings.isMultiplayer);
        if (!actionRequest.has_value())
        {
            tableView.value().drawShowdownResult(layoutInfo);
        }
    }

#ifndef NDEBUG
    ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
    ImGui::Begin("DEBUGLOG");
    ImGui::BeginChild("LOGSCROLL");
    for (const auto& line : eventLog) ImGui::TextUnformatted(line.c_str());
    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) ImGui::SetScrollHereY(1.0f);
    ImGui::EndChild();
    ImGui::End();
#endif

    if (!gameEndStatus.has_value())
    {
        actionHud.update(deltaTime, actionRequest);
        actionHud.drawTimer(layoutInfo);
        if (!isPaused)
        {
            actionHud.draw(layoutInfo, actionRequest);
        }
        else
        {
            PauseMenu::Action pauseResult = pauseMenu.draw(layoutInfo, resourceManager.getTextureRef(TextureNames::CARDS_ATLAS), resourceManager.getTextureRef(TextureNames::CARD_FRAME));
            switch (pauseResult)
            {
            case PauseMenu::Action::NONE:
                break;
            case PauseMenu::Action::RESUME:
                isPaused = false;
                break;
            case PauseMenu::Action::RETURN_TO_MAIN_MENU:
                currentScreen = Screen::MENU;
                resetGame();
                break;
            default:
                assert(false);
                break;
            }
        }
    }
    drawEndGameOptions(layoutInfo);
}

void Application::drawScene(std::vector<SpriteDrawData>& drawDatas)
{
    customFramebuffer.drawToFramebuffer();
    drawDatas.clear();

    if (tableView.has_value())
    {
        tableView.value().appendSprites(drawDatas);
    }

    for (const auto& d : drawDatas)
    {
        spriteRenderer.draw(d);
    }
}

void Application::drawEndGameOptions(const ViewportLayout& layoutInfo)
{
    if (!gameEndStatus.has_value()) return;

    auto position{ layoutInfo.getImGuiPosition({ VirtualResolution::WIDTH / 2, VirtualResolution::HEIGHT / 2 }) };

    ImGui::SetNextWindowPos({ position.x, position.y }, ImGuiCond_Always, { 0.5f, 0.5f });
    ImGui::SetNextWindowSize({ EndGameOverlay::WIDTH * layoutInfo.scale, EndGameOverlay::HEIGHT * layoutInfo.scale });

    ImGui::Begin("##ENDGAMEOPTIONS", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

    ImVec2 buttonSize{ ImGuiUtils::getButtonSizeForNButtons(2) };

    switch (gameEndStatus.value())
    {
    case GameEndStatus::LOSE:
        ImGui::TextUnformatted(EndGameOverlay::LOST_TEXT);
        break;
    case GameEndStatus::WIN:
        ImGui::TextUnformatted(EndGameOverlay::WIN_TEXT);
        break;
    case GameEndStatus::FAILED_TO_CONNECT:
        ImGui::TextUnformatted(EndGameOverlay::FAILED_TO_CONNECT_TEXT);
        break;
    case GameEndStatus::CONNECTION_LOST:
        ImGui::TextUnformatted(EndGameOverlay::CONNECTION_LOST_TEXT);
        break;
    case GameEndStatus::FAILED_TO_HOST:
        ImGui::TextUnformatted(EndGameOverlay::FAILED_TO_HOST_TEXT);
        break;
    case GameEndStatus::NICKNAME_TAKEN:
        ImGui::TextUnformatted(EndGameOverlay::NICKNAME_TAKEN_TEXT);
        break;
    case GameEndStatus::INVALID_NICKNAME:
        ImGui::TextUnformatted(EndGameOverlay::INVALID_NICKNAME_TEXT);
        break;
    case GameEndStatus::INTERRUPTED:
        assert(false);
        break;
    }

    bool didCorrectlyEndMP{ lastGameSettings.isMultiplayer && (gameEndStatus.value() == GameEndStatus::WIN || gameEndStatus.value() == GameEndStatus::LOSE) };
    bool didNotConnectCorrectly{ gameEndStatus.value() == GameEndStatus::FAILED_TO_CONNECT || gameEndStatus.value() == GameEndStatus::FAILED_TO_HOST };

    if (didCorrectlyEndMP || didNotConnectCorrectly || !lastGameSettings.isMultiplayer)
    {   
        bool hostMPCorrectlyEnd{ didCorrectlyEndMP && lastGameSettings.isHost };
        if (ImGui::Button((!lastGameSettings.isMultiplayer || hostMPCorrectlyEnd)? EndGameOverlay::RESTART_BUTTON_TEXT : EndGameOverlay::RETRY_BUTTON_TEXT, buttonSize))
        {
            startGame(lastGameSettings);
        }
        ImGui::SameLine();
    }
    if (ImGui::Button(EndGameOverlay::MAIN_MENU_BUTTON_TEXT, buttonSize))
    {
        resetGame();
        currentScreen = Screen::MENU;
    }
    ImGui::End();
}

void Application::resetGame()
{
    if (jThread.joinable())
    {
        jThread.request_stop();
        jThread.join();
    }
    isPaused = false;
    tableView.reset();
    actionRequest.reset();
    pauseTime = 0.0;
    gameEndStatus.reset();
    eventLog.clear();
    while (eventQueue.tryRetrieve() != std::nullopt) {}   // cleaning queue from previous game

}

void Application::drawWaitingForPlayers(const ViewportLayout& layoutInfo)
{
    auto position{ layoutInfo.getImGuiPosition({ VirtualResolution::WIDTH / 2, VirtualResolution::HEIGHT / 2 }) };
    ImGui::SetNextWindowPos({ position.x, position.y }, ImGuiCond_Always, { 0.5f, 0.5f });
    ImGui::SetNextWindowSize({ WaitingForPlayersOverlay::WIDTH * layoutInfo.scale, WaitingForPlayersOverlay::HEIGHT * layoutInfo.scale });

    ImGui::Begin("##CONNECTING", nullptr,
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

    ImGui::TextUnformatted(WaitingForPlayersOverlay::WAITING_FOR_PLAYERS_TEXT);

    ImVec2 buttonSize{ ImGuiUtils::getButtonSizeForNButtons(2) };

    if (ImGui::Button(WaitingForPlayersOverlay::CANCEL_BUTTON_TEXT, buttonSize))
    {
        // TODO FIX: CANCEL COULD FREEZE WINDOW - FIX DURING CHANGING ASYNC_CONNECT WITH TIMER
        resetGame();
        currentScreen = Screen::MENU;
    }
    ImGui::End();
}

Application::Application() 
    : spriteRenderer(resourceManager.loadShaderProgram(ShaderProgramNames::SPRITE_PROGRAM, FileNames::SPRITE_VERTEX_SHADER, FileNames::SPRITE_FRAGMENT_SHADER))
{
    resourceManager.loadTexture(TextureNames::CARDS_ATLAS, FileNames::CARDS_ATLAS_FILE);
    resourceManager.loadTexture(TextureNames::CHIP_TEXTURE, FileNames::CHIP_TEXTURE_FILE);
    resourceManager.loadTexture(TextureNames::CARD_FRAME, FileNames::CARD_FRAME_TEXTURE_FILE);
    lastTime = glfwGetTime();
}

void Application::startRenderLoop()
{
    std::vector<SpriteDrawData> drawDatas{};


    // render loop
    // -----------
    while (!glfwWindowShouldClose(appWindow.getWindowPtr()))
    {
        double nowTime{ glfwGetTime() };
        deltaTime = nowTime - lastTime;
        lastTime = nowTime;

        glfwPollEvents();

        int display_w, display_h;
        glfwGetFramebufferSize(appWindow.getWindowPtr(), &display_w, &display_h);
        auto layoutInfo{ customFramebuffer.computeViewportLayout(display_w, display_h) };

        ImGuiStyle& style = ImGui::GetStyle();
        style.FontScaleMain = UI_TEXT_SIZE * layoutInfo.scale / style.FontSizeBase;

        imGuiLayer.startImGuiNewFrames();

        // input
        // -----
        processInput();
        

        switch (currentScreen)
        {
        case Application::Screen::MENU:
            renderMenu(layoutInfo);
            break;
        case Application::Screen::GAME:
            renderGame(layoutInfo);
            break;
        default:
            assert(false);
            break;
        }


        drawScene(drawDatas);

        customFramebuffer.showInWindow(layoutInfo);

        imGuiLayer.renderImGui();

        glfwSwapBuffers(appWindow.getWindowPtr());
    }
}
