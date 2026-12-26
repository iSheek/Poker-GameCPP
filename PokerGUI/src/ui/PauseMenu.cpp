/**
 * @file PauseMenu.cpp
 * @brief File containing definition of PauseMenu class' methods
 */

#include "ui/PauseMenu.h"
#include "rendering/Framebuffer.h"
#include "GUIConstants.h"
#include "cards/CardFormatter.h"
#include "scene/CardObject.h"
#include "hand/HandEvaluator.h"

#include <imgui.h>
#include <algorithm>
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


void PauseMenu::drawHelp(const ViewportLayout& layout, const Texture& cardsAtlas, const Texture& frameTexture)
{
	ImVec2 buttonSize{ ImGui::GetContentRegionAvail().x, 0 };

	if (ImGui::Button(PauseConstants::BACK_BUTTON_TEXT, buttonSize))
	{
		currentTab = MenuTab::MAIN;
	}

	ImTextureRef imCardsAtlas{ static_cast<ImTextureID>(cardsAtlas.getId()) };
	ImTextureRef imFrameTexture{ static_cast<ImTextureID>(frameTexture.getId()) };

	ImVec2 cardSize{ PauseConstants::HELP_CARD_SIZE * layout.scale, PauseConstants::HELP_CARD_SIZE * layout.scale };
	ImU32 frameColor{ ImGui::ColorConvertFloat4ToU32({SpriteConstants::FRAME_MULTIPLIER.x, SpriteConstants::FRAME_MULTIPLIER.y, SpriteConstants::FRAME_MULTIPLIER.z, SpriteConstants::FRAME_MULTIPLIER.w })};

	ImGui::BeginChild("##exampleCards", {0,0});
	for (const auto& exampleHand : PauseConstants::EXAMPLE_HANDS)
	{
		ImGui::TextUnformatted(CardFormatter::getHandName(exampleHand.hand).c_str());
		ImGui::PushTextWrapPos();
		ImGui::TextUnformatted(exampleHand.description);
		ImGui::PopTextWrapPos();
		
		HandScore handScore{ HandEvaluator::Evaluate(std::vector<Card>(exampleHand.exampleCards.begin(), exampleHand.exampleCards.end())) };
		
		auto cardsToHighlight{ CardObjectUtils::getCardsToHighlight(handScore) };

		for (size_t i{ 0 }; i < exampleHand.exampleCards.size(); ++i)
		{
			auto pos{ ImGui::GetCursorScreenPos() };
			ImVec2 pMax{ pos.x + cardSize.x, pos.y + cardSize.y };

			glm::vec4 uv{ CardObjectUtils::getAtlasMappedUVRect(exampleHand.exampleCards[i]) };

			ImVec2 uv0{ uv.x, uv.y + uv.w };
			ImVec2 uv1{ uv.x + uv.z, uv.y };

			ImGui::GetWindowDrawList()->AddImage(imCardsAtlas, pos, pMax, uv0, uv1);

			auto it{ std::find(cardsToHighlight.begin(), cardsToHighlight.end(), exampleHand.exampleCards[i]) };
			if (it != cardsToHighlight.end())
			{
				ImGui::GetWindowDrawList()->AddImage(imFrameTexture, pos, pMax, {0,1}, {1,0}, frameColor);
			}
			ImGui::Dummy(cardSize);
			if (i + 1 == exampleHand.exampleCards.size())
			{
				break;
			}
			ImGui::SameLine();
		}

		ImGui::Separator();
	}
	ImGui::EndChild();

}


PauseMenu::Action PauseMenu::draw(const ViewportLayout& layout, const Texture& cardsAtlas, const Texture& frameTexture)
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
		drawHelp(layout, cardsAtlas, frameTexture);
		break;
	default:
		assert(false);
		break;
	}
	ImGui::End();

	return result;
}