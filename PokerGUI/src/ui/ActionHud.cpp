/**
* @file ActionHud.cpp
* @brief File containing definition of ActionHud class' methods
*/

#include "ui/ActionHud.h"

#include "GameEvents.h"
#include "rendering/Framebuffer.h"
#include "manager/BettingRules.h"
#include "GUIConstants.h"
#include "utils/LibConstants.h"
#include "player/ActionFormatter.h"
#include "player/PlayerAction.h"


#include <glm/glm.hpp>
#include <imgui.h>

#include <cfloat>
#include <cassert>
#include <cmath>
#include <algorithm>
#include <string>
#include <optional>


using namespace GUIConstants::Hud;

namespace
{
    /**
    * @brief Helper function used for drawing timer at the anchor, inside text will be aligned to the right
    * @param layout viewport layout for computing for the window's dimensions
    * @param font pointer at the imgui's font
    * @param fontSize size of the font
    * @param textAnchor location of the text anchor
    * @param textColor color of the text
    * @param text text to be drawn
    */
    void drawTimerAtAnchor(const ViewportLayout& layout, ImFont* font, float fontSize, glm::vec2 textAnchor, ImU32 textColor, const std::string& text)
    {
        ImVec2 lineSize{ font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, text.c_str()) };
        glm::vec2 linePos{ layout.getImGuiPosition(textAnchor) };
        linePos.x -= lineSize.x;
        linePos.y -= lineSize.y / 2;

        ImVec2 imGuiPos{ linePos.x, linePos.y };

        ImGui::GetForegroundDrawList()->AddText(font, fontSize, imGuiPos, textColor, text.c_str());
    }
}


void ActionHud::drawChooseAction(std::optional<ActionRequestEvent>& actionRequest, const BettingRules::AvailableOptions& options)
{
    if (options.actions.empty()) return;
    ImVec2 size{ ImGui::GetContentRegionAvail() };
    int n{ MAX_ACTION_BUTTONS };
    assert(static_cast<int>(options.actions.size()) <= n);

    float width{ (size.x - ((n - 1) * ImGui::GetStyle().ItemSpacing.x)) / n };

    ImVec2 buttonSize{ width, size.y };

    ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * ACTION_BUTTONS_FONT_MULTIPLIER);
    for (const auto& action : options.actions)
    {
        if (ImGui::Button(ActionFormatter::getStringFromAction(action).c_str(), buttonSize))
        {
            PlayerAction playerAction{};
            switch (action)
            {
            case ActionType::CALL:
            case ActionType::CHECK:
            case ActionType::FOLD:
                playerAction.actionType = action;
                playerAction.amount = 0;
                sendAction(actionRequest, playerAction);
                break;
            case ActionType::RAISE:
                hudMode = HudMode::SET_RAISE;
                break;
            case ActionType::NONE:
            default:
                assert(false);
                break;
            }
            break;
        }
        ImGui::SameLine();
    }
    ImGui::PopFont();
}

void ActionHud::drawSetRaise(std::optional<ActionRequestEvent>& actionRequest, const BettingRules::AvailableOptions& options, const ViewportLayout& layout)
{
    int step{ actionRequest.value().tableState.lastFullRaiseAmount };
    int minPutIn{ options.minRaiseTo - actionRequest.value().playerState.currentBet };
    int maxPutIn{ options.maxRaiseTo - actionRequest.value().playerState.currentBet };

    auto hudWidth{ ImGui::GetContentRegionAvail().x };

    ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * RAISE_SLIDER_FONT_MULTIPLIER);
    float textWidth{ ImGui::CalcTextSize(getLongestPossibleRaiseToString().c_str()).x };
    float restWidth{ hudWidth - textWidth - (2*ImGui::GetStyle().ItemSpacing.x)};
    assert(restWidth > 0.0f);
    restWidth = std::max(restWidth, 1.0f);

    float sliderWidth{ SLIDER_WIDTH_PERCENT * restWidth };
    float inputWidth{ restWidth - sliderWidth };

    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2{ ImGui::GetStyle().FramePadding.x, SLIDER_HEIGHT_PADDING * layout.scale });
    ImGui::SetNextItemWidth(sliderWidth);
    ImGui::SliderInt("##PUT IN:", &putInValue, minPutIn, maxPutIn, "", ImGuiSliderFlags_NoInput);
    if (ImGui::IsItemHovered())
    {
        putInValue += static_cast<int>(std::round(ImGui::GetIO().MouseWheel) * step);
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(inputWidth);
    ImGui::InputInt("##PutIn", &putInValue, step);

    ImGui::SameLine();
    std::string text{ RAISE_TO_TEXT };
    text += (std::to_string(putInValue + actionRequest.value().playerState.currentBet));
    ImGui::TextUnformatted(text.c_str());
    ImGui::PopFont();
    ImGui::PopStyleVar();

    ImVec2 availableSize{ ImGui::GetContentRegionAvail() };
    float gap{ RAISE_BUTTONS_GAP * layout.scale};

    float gridWidth{ (availableSize.x - gap) * RAISE_GRID_WIDTH_PERCENT };
    float rightColumnWidth{ availableSize.x - gap - gridWidth };

    float buttonWidthInGrid{ (gridWidth - ImGui::GetStyle().ItemSpacing.x) / 2 };
    float buttonHeight{ (availableSize.y - ImGui::GetStyle().ItemSpacing.y) / 2 };

    ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * RAISE_BUTTONS_FONT_MULTIPLIER);

    int currentPot{ static_cast<int>(actionRequest.value().tableState.currentPot) };

    // amount needed to be even with the highest bet (explicitly without using amountToCall for readability)
    int toEvenBet{actionRequest.value().tableState.currentHighestBet - actionRequest.value().playerState.currentBet};

    ImVec2 buttonSize{ buttonWidthInGrid, buttonHeight };

    ImGui::BeginGroup();
    if (ImGui::Button(MIN_BUTTON_TEXT, buttonSize))
    {
        putInValue = minPutIn;
    }
    ImGui::SameLine();
    if (ImGui::Button(HALF_BUTTON_TEXT, buttonSize))
    {
        // first you even out and after that you increase half of the pot value
        putInValue = toEvenBet + static_cast<int>((currentPot+toEvenBet)/2);
    }
    if (ImGui::Button(POT_BUTTON_TEXT, buttonSize))
    {
        // pot-size raise, first you even out and after that you increase another whole pot value, for example blinds 10/20 without raises -> raise to 70 (30 + 20 + 20) 
        // (currentPot contains all current bets)
        putInValue = currentPot + 2 * toEvenBet;
    }
    ImGui::SameLine();
    if (ImGui::Button(ALL_BUTTON_TEXT, buttonSize))
    {
        putInValue = maxPutIn;
    }
    ImGui::EndGroup();

    ImGui::SameLine(0, gap);

    ImVec2 backAndOkaySize{ rightColumnWidth, buttonSize.y };

    ImGui::BeginGroup();

    ImGui::PushStyleColor(ImGuiCol_Button, BACK_BUTTON_NORMAL_COLOR);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, BACK_BUTTON_HOVERED_COLOR);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, BACK_BUTTON_CLICKED_COLOR);
    if (ImGui::Button(BACK_BUTTON_TEXT, backAndOkaySize))
    {
        putInValue = 0;
        hudMode = HudMode::CHOOSE_ACTION;
    }
    ImGui::PopStyleColor(3);

    // clamp before ok so it will clamp before sending the value and after everything so it will take care of every way during inputting the value
    putInValue = std::clamp(putInValue, minPutIn, maxPutIn);

    ImGui::PushStyleColor(ImGuiCol_Button, OK_BUTTON_NORMAL_COLOR);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, OK_BUTTON_HOVERED_COLOR);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, OK_BUTTON_CLICKED_COLOR);
    if (ImGui::Button(OK_BUTTON_TEXT, backAndOkaySize))
    {
        PlayerAction playerAction
        {
            .actionType = ActionType::RAISE,
            .amount = putInValue + actionRequest.value().playerState.currentBet
        };
        sendAction(actionRequest, playerAction);
    }
    ImGui::PopStyleColor(3);
    ImGui::EndGroup();

    ImGui::PopFont();
}

void ActionHud::sendAction(std::optional<ActionRequestEvent>& actionRequest, const PlayerAction& playerAction)
{
    actionRequest.value().actionPromise.set_value(playerAction);
    actionRequest.reset();
    remainingTime.reset();
}

void ActionHud::newActionRequest(const ActionRequestEvent& actionRequest)
{
    if (hasTimeLimit)
    {
        remainingTime.emplace(LibConstants::MOVE_TIMER_SECONDS);
    }
    putInValue = BettingRules::getPossibleOptions(actionRequest.tableState, actionRequest.playerState).minRaiseTo - actionRequest.playerState.currentBet;
    hudMode = HudMode::CHOOSE_ACTION;
}

void ActionHud::draw(const ViewportLayout& layout, std::optional<ActionRequestEvent>& actionRequest)
{
	if (!actionRequest.has_value()) return;

	glm::vec2 leftUpperCorner{ layout.getImGuiPosition({HUD_LEFT_EDGE, HUD_TOP_EDGE}) };
	glm::vec2 size{ static_cast<float>((HUD_RIGHT_EDGE - HUD_LEFT_EDGE) * layout.scale), static_cast<float>((HUD_TOP_EDGE - HUD_BOTTOM_EDGE) * layout.scale) };

	ImGui::SetNextWindowPos({leftUpperCorner.x, leftUpperCorner.y});
	ImGui::SetNextWindowSize({ size.x, size.y });

	ImGui::Begin("ACTIONS", nullptr, 
		ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

        auto options{ BettingRules::getPossibleOptions(actionRequest.value().tableState, actionRequest.value().playerState) };
        switch (hudMode)
        {
        case HudMode::CHOOSE_ACTION:
            drawChooseAction(actionRequest, options);
            break;
        case HudMode::SET_RAISE:
            drawSetRaise(actionRequest, options, layout);
            break;
        default:
            assert(false);
            break;
        }

    ImGui::End();

}

void ActionHud::update(double deltaTime, std::optional<ActionRequestEvent>& actionRequest)
{
    if (!remainingTime.has_value() || !actionRequest.has_value()) return;

    remainingTime.value() -= deltaTime;

    if (remainingTime.value() <= 0)
    {
        auto options{ BettingRules::getPossibleOptions(actionRequest.value().tableState, actionRequest.value().playerState) };

        PlayerAction playerAction{};
        auto it{ std::find(options.actions.begin(), options.actions.end(), ActionType::CHECK) };
        if (it != options.actions.end())
        {
            playerAction.actionType = ActionType::CHECK;
        }
        else
        {
            playerAction.actionType = ActionType::FOLD;
        }
        
        sendAction(actionRequest, playerAction);
    }
}

void ActionHud::drawTimer(const ViewportLayout& layout)
{
    if (!remainingTime.has_value()) return;
    
    double time{ remainingTime.value() };

    std::string timeText{ std::to_string(static_cast<int>(std::ceil(time))) };
    
    ImU32 timerColor{ time < MoveTimer::WARNING_SECONDS ? MoveTimer::WARNING_COLOR : MoveTimer::NORMAL_COLOR };

    drawTimerAtAnchor(layout, ImGui::GetFont(), MoveTimer::TEXT_SIZE*layout.scale, MoveTimer::ANCHOR, timerColor, MoveTimer::PREFIX_TEXT + timeText);

}
