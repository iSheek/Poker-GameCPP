/**
 * @file PauseMenu.cpp
 * @brief File containing definition of PauseMenu class' methods
 */

#include "PauseMenu.h"
#include "Framebuffer.h"
#include "GUIConstants.h"
#include "CardFormatter.h"

#include <imgui.h>
#include <cassert>

using namespace GUIConstants;

PauseMenu::Action PauseMenu::drawMain()
{

	ImVec2 buttonSize{ ImGui::GetContentRegionAvail().x, 0 };

	if (ImGui::Button(PauseConstants::RESUME_BUTTON_TEXT, buttonSize))
	{
		return PauseMenu::Action(Action::RESUME);
	}

	if (ImGui::Button(PauseConstants::HELP_BUTTON_TEXT, buttonSize))
	{
		currentTab = MenuTab::HELP;
	}

	if (ImGui::Button(PauseConstants::BACK_TO_MAIN_MENU_TEXT, buttonSize))
	{
		return PauseMenu::Action(Action::RETURN_TO_MAIN_MENU);
	}

	return Action::NONE;
}


void PauseMenu::drawHelp()
{
	ImVec2 buttonSize{ ImGui::GetContentRegionAvail().x, 0 };

	if (ImGui::Button(PauseConstants::BACK_BUTTON_TEXT, buttonSize))
	{
		currentTab = MenuTab::MAIN;
	}

	for (const auto& exampleHand : PauseConstants::EXAMPLE_HANDS)
	{
		ImGui::TextUnformatted(CardFormatter::getHandName(exampleHand.hand).c_str());
		for (size_t i{ 0 }; i < exampleHand.exampleCards.size(); ++i)
		{
			ImGui::TextUnformatted(CardFormatter::getCardName(exampleHand.exampleCards[i]).shortCardString().c_str());
			if (i + 1 == exampleHand.exampleCards.size())
			{
				break;
			}
			ImGui::SameLine();
		}
		ImGui::PushTextWrapPos();
		ImGui::TextUnformatted(exampleHand.description);
		ImGui::PopTextWrapPos();
		ImGui::TextUnformatted("==========================================");
	}

}


PauseMenu::Action PauseMenu::draw(const ViewportLayout& layout)
{
    auto position{ layout.getImGuiPosition({ VirtualResolution::WIDTH / 2, VirtualResolution::HEIGHT / 2 }) };

    ImGui::SetNextWindowPos({ position.x, position.y }, ImGuiCond_Always, { 0.5f, 0.5f });
    ImGui::SetNextWindowSize({ PauseConstants::WIDTH * layout.scale, PauseConstants::HEIGHT * layout.scale });

	Action result{ Action::NONE };

	ImGui::Begin("##PAUSEMENU", nullptr,
		ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar);
	switch (currentTab)
	{
	case PauseMenu::MenuTab::MAIN:
		result = drawMain();
		break;
	case PauseMenu::MenuTab::HELP:
		drawHelp();
		break;
	default:
		assert(false);
		break;
	}
	ImGui::End();

	return result;
}