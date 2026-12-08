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
#include <iostream>


using namespace GUIConstants;

namespace {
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

        void operator()(const TableStateEvent& event)
        {
            std::string toPush{ "TABLESTATE: "};
            toPush += "AMOUNT TO CALL: ";
            toPush += std::to_string(event.tableState.amountToCall);
            toPush += " CURRENT POT: ";
            toPush += std::to_string(event.tableState.currentPot);
            eventLogRef.push_back(toPush);

            if (!tableViewRef.has_value())
            {
                tableViewRef.emplace(event.publicPlayersInfo, localNicknameRef, 
                    resourceManagerRef.getTextureRef(TextureNames::CHIP_TEXTURE), resourceManagerRef.getTextureRef(TextureNames::CARDS_ATLAS), resourceManagerRef.getTextureRef(TextureNames::CARD_FRAME));
            }
            tableViewRef.value().update(event.tableState, event.publicPlayersInfo);
        }
        void operator()(const PlayerActionEvent& event)
        {
            std::string toPush{ "PLAYERACTIONEVENT: " };
            toPush += "PLAYER: ";
            toPush += event.playerName + " ";
            toPush += ActionFormatter::getStringFromAction(event.action.actionType);
            toPush += " AMOUNT: ";
            toPush += std::to_string(event.action.amount);
            eventLogRef.push_back(toPush);
        }
        void operator()(const ShowdownEvent& event)
        {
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
            eventLogRef.push_back(toPush);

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
            std::string toPush{ "COMMUNITY CARD DEALT: " };
            auto card{ CardFormatter::getCardName(event.card) };
            toPush += card.cardRankStr + " " + card.cardSuitStr;
            eventLogRef.push_back(toPush);
        }
        void operator()(const PlayerCardDealtEvent& event)
        {
            std::string toPush{"PLAYER CARD DEALT: "};
            auto card{ CardFormatter::getCardName(event.card) };
            toPush += card.cardRankStr + " " + card.cardSuitStr;
            eventLogRef.push_back(toPush);
        }
        void operator()(const GameEndEvent& event)
        {
            std::string toPush{ "GAME END: " };
            toPush += GameEndStatusFormatter::getStringFromStatus(event.gameEndStatus);
            eventLogRef.push_back(toPush);
            gameEndStatusRef.emplace(event.gameEndStatus);
        }
        void operator()(ActionRequestEvent& event)
        {
            std::string toPush{ "YOUR TURN: " };
            toPush += "YOUR CHIPS: " + std::to_string(event.playerState.currentChips);
            toPush += " YOUR CURRENT BET: " + std::to_string(event.playerState.currentBet);
            eventLogRef.push_back(toPush);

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
{   // TODO COMMA CLOSES WINDOW ONLY FOR TESTING
    if (glfwGetKey(appWindow.getWindowPtr(), GLFW_KEY_COMMA) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(appWindow.getWindowPtr(), true);
    }
    
    // TODO SET UP SO YOU DONT HAVE TO PRESS SO QUICKLY
    if (glfwGetKey(appWindow.getWindowPtr(), GLFW_KEY_F11) == GLFW_PRESS)
    {
        appWindow.switchScreenMode();
    }
}

void Application::startGame(const GameSettings& gameSettings)
{
    resetGame();
    localPlayerNick = gameSettings.nickname;
    jThread = std::jthread([this, gameSettings](std::stop_token stopToken) {
        try {
            std::shared_ptr<IPlayerChannel> playerChannel{ std::make_shared<GUIPlayerChannel>(eventQueue, stopToken) };
            GameApplication gameApp{ gameSettings, playerChannel, stopToken };
            auto result{ gameApp.startSingleplayer() };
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
    MenuResult menuResult{ mainMenu.draw(layoutInfo) };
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
    case MenuResult::Action::NONE:
        break;
    default:
        assert(false);
        break;
    }
}

void Application::renderGame(const ViewportLayout& layoutInfo)
{
    if (pauseTime > 0)
    {
        pauseTime -= deltaTime;
    }
    else
    {
        receiveEvent();
    }

    if (tableView.has_value())
    {
        tableView.value().drawText(layoutInfo);
    }

    ImGui::SetNextWindowCollapsed(true, ImGuiCond_Once);
    ImGui::Begin("DEBUGLOG");
    ImGui::BeginChild("LOGSCROLL");
    for (const auto& line : eventLog) ImGui::TextUnformatted(line.c_str());
    if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) ImGui::SetScrollHereY(1.0f);
    ImGui::EndChild();
    ImGui::End();
    actionHud.draw(layoutInfo, actionRequest);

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

    ImVec2 buttonSize{ ImGui::GetContentRegionAvail().x/2, 0 };

    if (gameEndStatus.value() == GameEndStatus::LOSE)
    {
        ImGui::TextUnformatted(EndGameOverlay::LOST_TEXT);
    }
    else if (gameEndStatus.value() == GameEndStatus::WIN)
    {
        ImGui::TextUnformatted(EndGameOverlay::WIN_TEXT);
    }

    if (ImGui::Button(EndGameOverlay::RESTART_BUTTON_TEXT, buttonSize))
    {
        startGame(lastGameSettings);
    }
    ImGui::SameLine();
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
    tableView.reset();
    actionRequest.reset();
    pauseTime = 0.0;
    gameEndStatus.reset();
    eventLog.clear();
    while (eventQueue.tryRetrieve() != std::nullopt) {}   // cleaning queue from previous game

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

        imGuiLayer.startImGuiNewFrames();

        // input
        // -----
        processInput();
        
        int display_w, display_h;
        glfwGetFramebufferSize(appWindow.getWindowPtr(), &display_w, &display_h);
        auto layoutInfo{ customFramebuffer.computeViewportLayout(display_w, display_h) };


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
