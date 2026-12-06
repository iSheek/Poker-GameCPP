/**
 * @file TableView.cpp
 * @brief File containing definition of TableView class' methods
 */

#include "TableView.h"
#include "ChipStack.h"
#include "Framebuffer.h"
#include "ShowdownResult.h"

#include "GUIConstants.h"
#include <imgui.h>
#include <cfloat>
#include <algorithm>
#include <vector>
#include <string>
#include <cassert>

using namespace GUIConstants;

namespace {
	/**
	* @brief Helper function that gets position of community card
	* @param cardNumber what (0-4) card we want position of
	* @return position of the card
	*/
	glm::vec2 getCommunityCardPosition(int cardNumber)
	{
		assert(cardNumber > -1 && cardNumber < Table::COMMUNITY_CARDS_COUNT);

		glm::vec2 position{
		TableSlot::CENTER_OF_TABLE.x + ((cardNumber - 2)*(SpriteConstants::CARD_VISIBLE_WIDTH + TableSlot::COMMUNITY_CARDS_GAP)),
		TableSlot::CENTER_OF_TABLE.y
		};

		return position;
	}

	/**
	* @brief Helper enum used for setting where text should be aligned from
	*/
	enum class TextAlignment
	{
		LEFT,
		MIDDLE
	};

	/**
	* @brief Helper function that draws at the text anchor
	* @param layout viewport layout for computing for the window's dimensions
	* @param font pointer at the imgui's font
	* @param fontSize size of the font
	* @param textAnchor location of the text anchor
	* @param textColor color of the text
	* @param text text to be drawn
	* @param alignment where text should be aligned
	*/
	void drawTextAtAnchor(const ViewportLayout& layout, ImFont* font, float fontSize, glm::vec2 textAnchor, ImU32 textColor, const std::string& text, TextAlignment alignment = TextAlignment::MIDDLE)
	{
		ImVec2 lineSize{ font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, text.c_str()) };

		glm::vec2 linePos{ layout.getImGuiPosition(textAnchor) };
		switch (alignment)
		{
		case TextAlignment::MIDDLE:
			linePos.x -= lineSize.x / 2;
			linePos.y -= lineSize.y / 2;
			break;
		case TextAlignment::LEFT:
			linePos.y -= lineSize.y / 2;
			break;
		default:
			assert(false);
			break;
		}

		ImVec2 imGuiPos{ linePos.x, linePos.y };

		ImGui::GetBackgroundDrawList()->AddText(font, fontSize, imGuiPos, textColor, text.c_str());
	}
}

TableView::TableView(const std::vector<PublicPlayerInfo>& playerInfos, const std::string& ourNick, const Texture& chipTexture, const Texture& cardTexture, const Texture& cardFrameTexture) :
	potChipStack(ChipStackUtils::buildChipStackDrawData(chipTexture, TableSlot::POT_STACK_CENTER), 0),
	communityCards{
		CardObject{CardObjectUtils::buildCardDrawData(cardTexture, getCommunityCardPosition(0)), Card{}, cardFrameTexture},
		CardObject{CardObjectUtils::buildCardDrawData(cardTexture, getCommunityCardPosition(1)), Card{}, cardFrameTexture},
		CardObject{CardObjectUtils::buildCardDrawData(cardTexture, getCommunityCardPosition(2)), Card{}, cardFrameTexture},
		CardObject{CardObjectUtils::buildCardDrawData(cardTexture, getCommunityCardPosition(3)), Card{}, cardFrameTexture},
		CardObject{CardObjectUtils::buildCardDrawData(cardTexture, getCommunityCardPosition(4)), Card{}, cardFrameTexture}
	}, ourNickname(ourNick)
{
	setupPlayerSlots(playerInfos, chipTexture, cardTexture, cardFrameTexture);

}

void TableView::update(const TableState& tableState, const std::vector<PublicPlayerInfo>& playerInfos)
{
	std::array<bool, MAX_PLAYERS> updatedSlots{};
	assert(playerInfos.size() <= playerSlots.size());

	int betSum{ 0 };
	for (const auto& playerInfo : playerInfos)
	{
		playerSlots[nickSlotMap.at(playerInfo.name)].updateSlot(playerInfo);
		updatedSlots[nickSlotMap[playerInfo.name]] = true;
		betSum += playerInfo.currentBet;
	}

	for (size_t i{0}; i < playerSlots.size(); ++i)
	{
		if (!updatedSlots[i])
		{
			playerSlots[i].setOutOfGame(true);
		}
	}

	if (isWaitingForNextDeal)
	{
		for (auto& playerSlot : playerSlots )
		{
			playerSlot.giveCardBacks();
		}
		isWaitingForNextDeal = false;
	}

	potChipStack.setAmount(static_cast<int>(tableState.currentPot - betSum));

	visibleCommunityCards = static_cast<int>(tableState.communityCards.size());
	assert(visibleCommunityCards <= Table::COMMUNITY_CARDS_COUNT);

	for (size_t i{ 0 }; i < tableState.communityCards.size(); ++i)
	{
		communityCards[i].setCard(tableState.communityCards[i]);
	}


}

void TableView::appendSprites(std::vector<SpriteDrawData>& allSpritesData) const
{
	potChipStack.appendSprites(allSpritesData);

	for (int i{ 0 }; i < visibleCommunityCards; ++i)
	{
		communityCards[i].appendSprites(allSpritesData);
	}

	for (const auto& playerSlot : playerSlots)
	{
		playerSlot.appendSprites(allSpritesData);
	}

}

void TableView::showPlayersCardsForShowdown(const ShowdownResult& result)
{
	for (const auto& playerHand : result.playersHands)
	{
		playerSlots[nickSlotMap.at(playerHand.name)].setRealCards(playerHand.cards);
	}
}

void TableView::drawText(const ViewportLayout& layout) const
{
	float fontSize{ static_cast<float>(TableSlot::BASE_TEXT_HEIGHT * layout.scale) };
	auto font{ ImGui::GetFont() };

	for (const auto& playerSlot : playerSlots)
	{
		
		
		std::string firstLineString{ playerSlot.getNickname() };
		std::string secondLineString{ std::to_string(playerSlot.getChipsAmount()) };
		ImU32 textColor{};

		if (playerSlot.getIsOutOfGame())
		{
			textColor = TableSlot::TEXT_COLOR::OUT_OF_GAME_COLOR;
			secondLineString = TableSlot::OUT_OF_GAME_CHIPS_TEXT;
		}
		else if (playerSlot.getHasFolded())
		{
			textColor = TableSlot::TEXT_COLOR::FOLDED_COLOR;
		}
		else
		{
			textColor = TableSlot::TEXT_COLOR::IN_GAME_COLOR;
		}

		glm::vec2 firstLineAnchor{ playerSlot.getTextAnchor(1) };
		glm::vec2 secondLineAnchor{ playerSlot.getTextAnchor(2) };

		drawTextAtAnchor(layout, font, fontSize, firstLineAnchor, textColor, firstLineString, TextAlignment::MIDDLE);
		drawTextAtAnchor(layout, font, fontSize, secondLineAnchor, textColor, secondLineString, TextAlignment::MIDDLE);
	
	}

	if (potChipStack.getAmount() > 0)
	{
		drawTextAtAnchor(layout, font, fontSize, TableSlot::POT_TEXT_ANCHOR, TableSlot::TEXT_COLOR::IN_GAME_COLOR, std::to_string(potChipStack.getAmount()), TextAlignment::LEFT);
	}
}

void TableView::setupPlayerSlots(const std::vector<PublicPlayerInfo>& playerInfos, const Texture& chipTexture, const Texture& cardTexture, const Texture& cardFrameTexture)
{
	assert(playerInfos.size() <= MAX_PLAYERS && playerInfos.size() >= MIN_PLAYERS);

	playerSlots.reserve(playerInfos.size());

	const auto& indices{ TableSlot::INDICES_FOR_N_PLAYERS[playerInfos.size()-2] };

	auto it{ std::find_if(playerInfos.begin(), playerInfos.end(), [this](const PublicPlayerInfo& a) {return a.name == ourNickname; }) };
	assert(it != playerInfos.end());

	int playerIndex{static_cast<int>(std::distance(playerInfos.begin(), it))};

	int offset{static_cast<int>(playerInfos.size() - playerIndex)};

	for (size_t i = 0; i < playerInfos.size(); ++i)
	{
		assert((indices[(i + offset) % playerInfos.size()]) < TableSlot::CENTERS_OF_SLOTS.size());
		playerSlots.emplace_back(TableSlot::CENTERS_OF_SLOTS[indices[(i + offset) % playerInfos.size()]], playerInfos[i].name, chipTexture, cardTexture, cardFrameTexture);
		nickSlotMap[playerInfos[i].name] = static_cast<int>(i);
	}

}
