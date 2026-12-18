/**
 * @file TableView.cpp
 * @brief File containing definition of TableView class' methods
 */

#include "TableView.h"
#include "ChipStack.h"
#include "CardFormatter.h"
#include "Framebuffer.h"
#include "ShowdownResult.h"
#include "PlayerAction.h"
#include "ActionFormatter.h"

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

	/**
	* @brief Helper function that draws text with the background
	* @param layout viewport layout for computing for the window's dimensions
	* @param font pointer at the imgui's font
	* @param fontSize size of the font
	* @param textAnchor location of the text anchor
	* @param textColor color of the text
	* @param texts array containing up to 2 texts to be drawn
	* @param backgroundColor color of the background
	* @param minimalBackgroundSize minimal desired size of the background
	*/
	void drawLabelWithBackground(const ViewportLayout& layout, ImFont* font, float fontSize, glm::vec2 textAnchor, ImU32 textColor, 
		const std::array<std::string, 2>& texts, ImU32 backgroundColor, glm::vec2 minimalBackgroundSize)
	{
		bool hasTwoLines{ !texts[1].empty() };
		
		ImVec2 firstTextSize{ font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, texts[0].c_str()) };
		
		ImVec2 wholeTextSize{ firstTextSize };

		if (hasTwoLines)
		{
			ImVec2 secondTextSize{ font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, texts[1].c_str()) };

			wholeTextSize = {std::max(firstTextSize.x, secondTextSize.x), 
				firstTextSize.y + secondTextSize.y + (TableSlot::LABEL_TEXT_MARGIN * layout.scale) };

		}

		wholeTextSize = {wholeTextSize.x + (2*TableSlot::LABEL_TEXT_EDGE_MARGIN * layout.scale), 
			wholeTextSize.y + (2*TableSlot::LABEL_TEXT_EDGE_MARGIN * layout.scale) };

		glm::vec2 realPixelSize { minimalBackgroundSize.x * layout.scale, minimalBackgroundSize.y * layout.scale };

		ImVec2 backgroundSize{ std::max(wholeTextSize.x, realPixelSize.x), std::max(wholeTextSize.y, realPixelSize.y)};

		auto rectangleCenter{ layout.getImGuiPosition(textAnchor) };
		
		ImVec2 halfBackgroundSize{ backgroundSize.x / 2, backgroundSize.y / 2 };
		ImVec2 leftUpperCorner{rectangleCenter.x - halfBackgroundSize.x, rectangleCenter.y - halfBackgroundSize.y };
		ImVec2 rightDownCorner{ rectangleCenter.x + halfBackgroundSize.x,  rectangleCenter.y + halfBackgroundSize.y };

		ImGui::GetBackgroundDrawList()->AddRectFilled(leftUpperCorner, rightDownCorner, backgroundColor);
		
		if (!hasTwoLines)
		{
			drawTextAtAnchor(layout, font, fontSize, textAnchor, textColor, texts[0]);
		}
		else
		{
			auto anchorHeightDistance{ ((fontSize / layout.scale) + TableSlot::LABEL_TEXT_MARGIN ) / 2 };
			glm::vec2 firstTextAnchor{ textAnchor.x, textAnchor.y + anchorHeightDistance };
			glm::vec2 secondTextAnchor{ textAnchor.x, textAnchor.y - anchorHeightDistance };

			drawTextAtAnchor(layout, font, fontSize, firstTextAnchor, textColor, texts[0]);
			drawTextAtAnchor(layout, font, fontSize, secondTextAnchor, textColor, texts[1]);
		}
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
		auto index{ nickSlotMap.at(playerInfo.name) };
		playerSlots[index].updateSlot(playerInfo);
		updatedSlots[index] = true;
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
		showdownResult.reset();
		refreshHighlight();
	}

	potChipStack.setAmount(static_cast<int>(tableState.currentPot - betSum));

	int currentVisibleCards{ static_cast<int>(tableState.communityCards.size()) };
	if (currentVisibleCards != visibleCommunityCards)
	{
		for (auto& playerSlot : playerSlots )
		{
			playerSlot.clearLastAction();
		}
	}
	visibleCommunityCards = currentVisibleCards;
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
		auto it{ nickSlotMap.find(playerHand.name) };
		if(it != nickSlotMap.end()) playerSlots[it->second].setRealCards(playerHand.cards);
	}

	showdownResult.emplace(result);
	refreshHighlight();
}

void TableView::drawText(const ViewportLayout& layout, bool willShowSpectatorMode) const
{
	float fontSize{ static_cast<float>(TableSlot::BASE_TEXT_HEIGHT * layout.scale) };
	auto font{ ImGui::GetFont() };

	const std::vector<PotWinners>* allPotWinners{};

	if (showdownResult.has_value())
	{
		allPotWinners = &showdownResult.value().potWinners;
	}

	for (const auto& playerSlot : playerSlots)
	{
		std::string firstLineString{ playerSlot.getNickname() };
		std::string secondLineString{ std::to_string(playerSlot.getChipsAmount()) };
		ImU32 textColor{};
		
		bool isWinner{ false };
		if (allPotWinners != nullptr)
		{
			for (const auto& potWinners : *allPotWinners)
			{
				auto it{ std::find(potWinners.winnersNames.begin(), potWinners.winnersNames.end(), playerSlot.getNickname()) };
				if (it != potWinners.winnersNames.end())
				{
					isWinner = true;
					break;
				}
			}
		}
		if (isWinner)
		{
			textColor = TableSlot::TEXT_COLOR::POT_WINNER_COLOR;
		}
		else if (playerSlot.getIsOutOfGame())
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

		if (!playerSlot.getIsOutOfGame() && playerSlot.getNickname() != ourNickname)
		{
			std::array<std::string, 2> actionInfos{};
			if (playerSlot.getHasFolded())
			{
				actionInfos[0] = ActionFormatter::getStringFromAction(ActionType::FOLD);
			}
			else if (auto playerAction = playerSlot.getLastAction())
			{
				actionInfos[0] = ActionFormatter::getStringFromAction(playerAction.value().actionType);
				if (playerAction.value().actionType == ActionType::RAISE) actionInfos[1] = std::to_string(playerAction.value().amount);
			}

			if (!actionInfos[0].empty())
			{
				drawLabelWithBackground(layout, font, TableSlot::LABEL_TEXT_SIZE * layout.scale, playerSlot.getLabelAnchor(),
					TableSlot::LABEL_TEXT_COLOR, actionInfos, TableSlot::LABEL_BACKGROUND_COLOR, TableSlot::MINIMAL_LABEL_BACKGROUND_SIZE);
			}
		}
	}

	if (getIsLocalPlayerOut() && willShowSpectatorMode)
	{
		std::array<std::string, 2> spectatorTexts{TableSlot::SPECTATOR_FIRST_LINE, TableSlot::SPECTATOR_SECOND_LINE};

		drawLabelWithBackground(layout, font, TableSlot::LABEL_TEXT_SIZE * layout.scale, playerSlots[nickSlotMap.at(ourNickname)].getLabelAnchor(),
			TableSlot::LABEL_TEXT_COLOR, spectatorTexts, TableSlot::LABEL_BACKGROUND_COLOR, TableSlot::MINIMAL_LABEL_BACKGROUND_SIZE);
	}

	if (potChipStack.getAmount() > 0)
	{
		drawTextAtAnchor(layout, font, fontSize, TableSlot::POT_TEXT_ANCHOR, TableSlot::TEXT_COLOR::IN_GAME_COLOR, std::to_string(potChipStack.getAmount()), TextAlignment::LEFT);
	}
}

void TableView::setPlayerLastAction(const std::string& playerNick, const PlayerAction& playerAction)
{
	if (playerAction.actionType == ActionType::RAISE)
	{
		for (auto& playerSlot : playerSlots)
		{
			playerSlot.clearLastAction();
		}
	}
	if (playerNick == ourNickname) return;

	auto it{ nickSlotMap.find(playerNick)};

	if (it == nickSlotMap.end())
	{
		assert(false);
		return;
	}
	playerSlots[it->second].setLastAction(playerAction);	
}

void TableView::drawShowdownResult(const ViewportLayout& layout) const
{
	if (!showdownResult.has_value()) return;

	const auto& result{ showdownResult.value() };

	if (result.potWinners.empty()) return;
	if (result.potWinners[0].winnersNames.empty()) return;



	auto it{ std::find_if(result.playersHands.begin(), result.playersHands.end(),
		[&result](const PlayerHand& playerHand) {
		return playerHand.name == result.potWinners[0].winnersNames[0];
		}) };

	std::optional<PokerHand> winningHand{};

	if (it != result.playersHands.end())
	{
		winningHand.emplace(it->hand.hand);
	}

	std::string firstLine{ };


	if (result.potWinners[0].winnersNames.size() == 1)
	{
		firstLine = Hud::SCORE_WINNER_TEXT;
		firstLine += result.potWinners[0].winnersNames[0];
	}
	else if (result.potWinners[0].winnersNames.size() > 1)
	{
		firstLine = Hud::SCORE_SPLIT_TEXT;
		firstLine += std::to_string(result.potWinners[0].winnersNames.size());
		firstLine += Hud::SCORE_SPLIT_PLAYERS_TEXT;
	}
	
	std::string secondLine{};

	if (winningHand.has_value())
	{
		secondLine = Hud::SCORE_WINNING_HAND_TEXT;
		secondLine += CardFormatter::getHandName(winningHand.value());
	}
	
	drawLabelWithBackground(layout, ImGui::GetFont(), Hud::SCORE_TEXT_SIZE*layout.scale, Hud::MIDDLE_HUD_POINT, Hud::SCORE_TEXT_COLOR, 
		{ {firstLine, secondLine} }, Hud::SCORE_BACKGROUND_COLOR, Hud::HUD_SIZE);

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

void TableView::removeAllHighlights()
{
	for (auto& card : communityCards)
	{
		card.setIsHighlighted(false);
	}
	for (auto& playerSlot : playerSlots)
	{
		playerSlot.removeHighlightsFromCards();
	}
}

void TableView::refreshHighlight()
{
	removeAllHighlights();

	if (!showdownResult.has_value()) return;
	if (showdownResult.value().playersHands.empty()) return;

	const auto& potResult{ showdownResult.value() };
	if (potResult.potWinners.empty()) return;

	for (const auto& winnerNickname : potResult.potWinners[0].winnersNames)
	{
		auto itHand{ std::find_if(potResult.playersHands.begin(), potResult.playersHands.end(), [&winnerNickname](const PlayerHand& a) {return a.name == winnerNickname; }) };
		if (itHand != potResult.playersHands.end())
		{
			auto cardsToHighlight{ CardObjectUtils::getCardsToHighlight(itHand->hand) };
			auto itSlot = nickSlotMap.find(winnerNickname);
			if(itSlot != nickSlotMap.end()) playerSlots[itSlot->second].highlightIfCardOnList(cardsToHighlight);
			highlightIfCommunityCardOnList(cardsToHighlight);
		}

	}
}

void TableView::highlightIfCommunityCardOnList(const std::vector<Card>& cardsToHighlight)
{
	for (auto& communityCard : communityCards )
	{
		auto it{ std::find(cardsToHighlight.begin(), cardsToHighlight.end(), communityCard.getCard()) };
		if (it != cardsToHighlight.end())
		{
			communityCard.setIsHighlighted(true);
		}
	}
}
