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
    localPlayerNick = gameSettings.nickname;
    tableView.reset();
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
        .pauseTimeRef = pauseTime
    };

    std::visit(visitor, retrievedEvent.value());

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
    // Our state
    bool show_demo_window = true;
    ImVec4 clear_color = TABLE_COLOR;        // poker table color

    const Texture& pokerAtlas = resourceManager.getTextureRef(TextureNames::CARDS_ATLAS);
    const Texture& chipTex = resourceManager.getTextureRef(TextureNames::CHIP_TEXTURE);

    glm::vec2 testPosition = glm::vec2(320.0f, 180.0f);
    glm::vec2 testSize = glm::vec2(64.0f, 64.0f);
    float testRotation = 0.0f;


    const Texture& frame = resourceManager.getTextureRef(TextureNames::CARD_FRAME);
    std::vector<SpriteDrawData> drawDatas{};


    SpriteDrawData testChip
    {
        .texture = chipTex,
        .position = glm::round(GUIConstants::TableSlot::POT_STACK_CENTER - GUIConstants::TableSlot::Chipstacks::STACK_BOX_CENTER_OFFSET),
        .size = glm::vec2(16.0f, 14.0f),
        .rotation = testRotation,
        .UVrect = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f)
    };

    SpriteDrawData testCard
    {
        .texture = pokerAtlas,
        .position = testPosition,
        .size = testSize,
        .rotation = testRotation
    };

    int rank{1};
    int color{ 1 };
    bool isHidden{ false };
    bool isHighlighted{ false };
    int amount{ 1000 };

    ChipStack testChipStack{ testChip, 5000 };


    CardObject testCardObject{ testCard, Card{ CardSuit::HEARTS, CardRank::ACE }, frame };

    GameSettings testSettings{
        .isMultiplayer{false },
        .isHost{true},
        .nickname{"TESTGUI"},
        .ipAddress{"127.0.0.1"},
        .port{1234},
        .startingChips{3000},
        .playerCount{8}
    };

    startGame(testSettings);

    int valueToRaise{};

    glm::vec2 testPositionSlot{GUIConstants::TableSlot::CENTERS_OF_SLOTS[0]};


    SpriteDrawData testSlotFrame
    {
        .texture = frame,
        .position = testPositionSlot,
        .size = glm::vec2(100.0f, 88.0f),
        .rotation = 0.0f,
        .UVrect = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f),
        .multiplier = glm::vec4(1.0f, 0.0f, 0.0f, 0.4f)
    };


    std::vector<PlayerSlot> TESTPLAYERSLOTS{};

    for (const auto& p : GUIConstants::TableSlot::CENTERS_OF_SLOTS)
    {
        TESTPLAYERSLOTS.emplace_back(p, "TESTNICK", chipTex, pokerAtlas, frame);
    }
    //PlayerSlot playerSlot{ testPositionSlot, "TESTNICK", resourceManager.getTextureRef(TextureNames::CHIP_TEXTURE),
    //    resourceManager.getTextureRef(TextureNames::CARDS_ATLAS), 
    //    resourceManager.getTextureRef(TextureNames::CARD_FRAME)};

    std::vector<CardObject> TESTCOMMUNITYCARDS{};

    for (int i = 0; i < 5; i++)
    {
        glm::vec2 pos{ 320 + ((i - 2) * (42 + 4)), 180 };
        SpriteDrawData testCARDPOS{ testCard };
        testCARDPOS.position = pos;
        TESTCOMMUNITYCARDS.emplace_back(testCARDPOS, Card{}, frame);
    }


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

        if (pauseTime > 0)
        {
            pauseTime -= deltaTime;
        }
        else
        {
            receiveEvent();
        }
        // TODO DELETE THIS AFTER CREATING OWN INTERFACE
        //if (show_demo_window)
        //    ImGui::ShowDemoWindow(&show_demo_window);

        int display_w, display_h;
        glfwGetFramebufferSize(appWindow.getWindowPtr(), &display_w, &display_h);
        auto layoutInfo{ customFramebuffer.computeViewportLayout(display_w, display_h) };
        if (tableView.has_value())
        {
            tableView.value().drawText(layoutInfo);
        }

        ImGui::Begin("DEBUGLOG");
        ImGui::BeginChild("LOGSCROLL");
        for (const auto& line : eventLog) ImGui::TextUnformatted(line.c_str());
        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) ImGui::SetScrollHereY(1.0f);
        ImGui::EndChild();
        ImGui::End();

        ImGui::Begin("ACTIONS");
        if (actionRequest.has_value())
        {
            auto options{ BettingRules::getPossibleOptions(actionRequest.value().tableState, actionRequest.value().playerState) };

            if (std::find(options.actions.begin(), options.actions.end(), ActionType::RAISE) != options.actions.end())
            {
                valueToRaise = std::clamp(valueToRaise, options.minRaiseTo, options.maxRaiseTo);
                ImGui::SliderInt("RAISE TO:", &valueToRaise, options.minRaiseTo, options.maxRaiseTo);
            }

            for (const auto& action : options.actions )
            {
                if (ImGui::Button(ActionFormatter::getStringFromAction(action).c_str()))
                {
                    PlayerAction playerAction{};
                    switch (action)
                    {
                    case ActionType::CALL:
                    case ActionType::CHECK:
                    case ActionType::FOLD:
                        playerAction.actionType = action;
                        playerAction.amount = 0;
                        break;
                    case ActionType::RAISE:
                        playerAction.actionType = action;
                        playerAction.amount = valueToRaise;
                        break;
                    case ActionType::NONE:
                    default:
                        assert(false);
                        break;
                    }

                    actionRequest.value().actionPromise.set_value(playerAction);
                    actionRequest.reset();
                    break;
                }
            }

            
        }
        ImGui::End();

        ImGui::Begin("TESTSCREEN");
        //ImGui::SliderInt("Rank", &rank, 1, 13);
        //ImGui::SliderInt("Color", &color, 1, 4);
        //ImGui::Checkbox("isHighlighted", &isHighlighted);
        //ImGui::Checkbox("isHidden", &isHidden);
        ImGui::Checkbox("setHasCards", &isHidden);
        ImGui::SliderInt("Amount", &amount, 0, 6000);
        ImGui::End();

        customFramebuffer.drawToFramebuffer();
        //glViewport(0, 0, display_w, display_h);
        //glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
        //glClear(GL_COLOR_BUFFER_BIT);

        //testCardObject.setCard(Card{ static_cast<CardSuit>(color), static_cast<CardRank>(rank) });
        //testCardObject.setIsHidden(isHidden);
        //testCardObject.setIsHighlighted(isHighlighted);

        //testChipStack.setAmount(amount);
        //for (auto& playerSlot : TESTPLAYERSLOTS)
        //{
        //    playerSlot.setHasCards(isHidden);
        //    playerSlot.setPlayerBetStackAmount(amount);
        //}
        drawDatas.clear();

        //testChipStack.appendSprites(drawDatas);
        //testCardObject.appendSprites(drawDatas);

        /*drawDatas.push_back(testSlotFrame);

        for (auto& playerSlot : TESTPLAYERSLOTS)
        {
            playerSlot.appendSprites(drawDatas);
        }
        
        for (auto& card : TESTCOMMUNITYCARDS)
        {
            card.appendSprites(drawDatas);
        }

        testChipStack.appendSprites(drawDatas);*/

        if (tableView.has_value())
        {
            tableView.value().appendSprites(drawDatas);
        }

        for (const auto& d : drawDatas)
        {
            spriteRenderer.draw(d);
        }

        customFramebuffer.showInWindow(layoutInfo);

        imGuiLayer.renderImGui();

        glfwSwapBuffers(appWindow.getWindowPtr());
    }
}
