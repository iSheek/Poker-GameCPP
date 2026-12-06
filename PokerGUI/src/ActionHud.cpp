
#include "ActionHud.h"

#include "GameEvents.h"
#include "Framebuffer.h"
#include "BettingRules.h"
#include "GUIConstants.h"
#include "ActionFormatter.h"
#include "PlayerAction.h"


#include <glm/glm.hpp>
#include <imgui.h>

#include <cassert>
#include <cmath>
#include <algorithm>
#include <string>
#include <optional>


using namespace GUIConstants::Hud;

void ActionHud::drawChooseAction(std::optional<ActionRequestEvent>& actionRequest, const BettingRules::AvailableOptions& options)
{
    for (const auto& action : options.actions)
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
                actionRequest.value().actionPromise.set_value(playerAction);
                actionRequest.reset();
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
}

void ActionHud::drawSetRaise(std::optional<ActionRequestEvent>& actionRequest, const BettingRules::AvailableOptions& options)
{
    int step{ actionRequest.value().tableState.lastFullRaiseAmount };
    int minPutIn{ options.minRaiseTo - actionRequest.value().playerState.currentBet };
    int maxPutIn{ options.maxRaiseTo - actionRequest.value().playerState.currentBet };

    auto hudWidth{ ImGui::GetContentRegionAvail().x };


    ImGui::SetNextItemWidth(SLIDER_WIDTH_PERCENT * hudWidth);
    ImGui::SliderInt("##PUT IN:", &putInValue, minPutIn, maxPutIn);
    if (ImGui::IsItemHovered())
    {
        putInValue += static_cast<int>(std::round(ImGui::GetIO().MouseWheel) * step);
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(INPUT_WIDTH_PERCENT * hudWidth);
    ImGui::InputInt("##PutIn", &putInValue, step);

    ImGui::SameLine();
    std::string text{ "RAISE TO: " };
    text += (std::to_string(putInValue + actionRequest.value().playerState.currentBet));
    ImGui::TextUnformatted(text.c_str());

    int currentPot{ static_cast<int>(actionRequest.value().tableState.currentPot) };

    // amount needed to be even with the highest bet (explicitly without using amountToCall for readability)
    int toEvenBet{actionRequest.value().tableState.currentHighestBet - actionRequest.value().playerState.currentBet};

    if (ImGui::Button(MIN_BUTTON_TEXT))
    {
        putInValue = minPutIn;
    }
    ImGui::SameLine();
    if (ImGui::Button(HALF_BUTTON_TEXT))
    {
        // first you even out and after that you increase half of the pot value
        putInValue = toEvenBet + static_cast<int>((currentPot+toEvenBet)/2);
    }
    ImGui::SameLine();
    if (ImGui::Button(POT_BUTTON_TEXT))
    {
        // pot-size raise, first you even out and after that you increase another whole pot value, for example blinds 10/20 without raises -> raise to 70 (30 + 20 + 20) 
        // (currentPot contains all current bets)
        putInValue = currentPot + 2 * toEvenBet;
    }
    ImGui::SameLine();
    if (ImGui::Button(ALL_BUTTON_TEXT))
    {
        putInValue = maxPutIn;
    }
    ImGui::SameLine();
    if (ImGui::Button(BACK_BUTTON_TEXT))
    {
        putInValue = 0;
        hudMode = HudMode::CHOOSE_ACTION;
    }

    // clamp before ok so it will clamp before sending the value and after everything so it will take care of every way during inputting the value
    putInValue = std::clamp(putInValue, minPutIn, maxPutIn);
    ImGui::SameLine();
    if (ImGui::Button(OK_BUTTON_TEXT))
    {
        PlayerAction playerAction
        {
            .actionType = ActionType::RAISE,
            .amount = putInValue + actionRequest.value().playerState.currentBet
        };
        actionRequest.value().actionPromise.set_value(playerAction);
        actionRequest.reset();
    }

}

void ActionHud::newActionRequest(const ActionRequestEvent& actionRequest)
{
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
            drawSetRaise(actionRequest, options);
            break;
        default:
            assert(false);
            break;
        }

    ImGui::End();

}
