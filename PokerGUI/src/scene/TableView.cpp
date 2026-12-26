/**
 * @file TableView.cpp
 * @brief File containing definition of TableView class' methods
 */

#include "scene/TableView.h"
#include "scene/ChipStack.h"
#include "cards/CardFormatter.h"
#include "rendering/Framebuffer.h"
#include "manager/ShowdownResult.h"
#include "player/PlayerAction.h"
#include "player/ActionFormatter.h"
#include "hand/HandEvaluator.h"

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
	enum class Alignment
	{
		LEFT,
		MIDDLE,
		RIGHT
	};

	/**
	* @brief Helper function that draws at the text anchor
	* @param layout viewport layout for computing for the window's dimensions
	* @param font pointer at the imgui's font
	* @param fontSize size of the font
	* @param textAnchor location of the text anchor
	* @param textColor color of the text
	* @param text text to be drawn
	* @param textAlignment where text should be aligned
	*/
	void drawTextAtAnchor(const ViewportLayout& layout, ImFont* font, float fontSize, glm::vec2 textAnchor, ImU32 textColor, const std::string& text, Alignment textAlignment = Alignment::MIDDLE)
	{
		ImVec2 lineSize{ font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, text.c_str()) };

		glm::vec2 linePos{ layout.getImGuiPosition(textAnchor) };
		switch (textAlignment)
		{
		case Alignment::MIDDLE:
			linePos.x -= lineSize.x / 2;
			linePos.y -= lineSize.y / 2;
			break;
		case Alignment::LEFT:
			linePos.y -= lineSize.y / 2;
			break;
		case Alignment::RIGHT:
			linePos.x -= lineSize.x;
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
	* @param alignment where background should be aligned (for RIGHT means that the anchor means right edge of the background)
	*/
	void drawLabelWithBackground(const ViewportLayout& layout, ImFont* font, float fontSize, glm::vec2 textAnchor, ImU32 textColor, 
		const std::array<std::string, 2>& texts, ImU32 backgroundColor, glm::vec2 minimalBackgroundSize, Alignment alignment = Alignment::MIDDLE)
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

		if (alignment == Alignment::RIGHT)
		{
			textAnchor.x -= backgroundSize.x / layout.scale / 2;
		}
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


	/**
	* @brief Helper function that draws dealer's marker at the anchor
	* @param layout viewport layout for computing for the window's dimensions
	* @param dealerMarkerAnchor anchor for the dealer's marker in virtual dimensions
	*/
	void drawDealerMarker(const ViewportLayout& layout, glm::vec2 dealerMarkerAnchor)
	{
		auto realAnchorLocation{ layout.getImGuiPosition(dealerMarkerAnchor) };

		ImGui::GetBackgroundDrawList()->AddCircleFilled({realAnchorLocation.x, realAnchorLocation.y}, TableSlot::DEALER_MARKER_RADIUS*layout.scale, TableSlot::DEALER_MARKER_BACKGROUND_COLOR);
		
		drawTextAtAnchor(layout, ImGui::GetFont(), TableSlot::DEALER_MARKER_SYMBOL_SIZE * layout.scale, dealerMarkerAnchor, TableSlot::DEALER_MARKER_SYMBOL_COLOR, TableSlot::DEALER_MARKER_SYMBOL);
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

	playerWithCurrentMove = tableState.playerWithCurrentMove;
	dealerName = tableState.dealerName;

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
	refreshHighlight();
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
	int sumPot{0};

	for (const auto& winners : result.potWinners )
	{
		sumPot += static_cast<int>(winners.potAmount);
	}
	if (!result.potWinners.empty())
	{
		potChipStack.setAmount(sumPot);
		for (auto& playerSlot : playerSlots)
		{
			playerSlot.clearBet();
		}
	}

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


	for (const auto& playerSlot : playerSlots)
	{
		std::string firstLineString{ playerSlot.getNickname() };
		std::string secondLineString{ std::to_string(playerSlot.getChipsAmount()) };
		ImU32 textColor{};
		

		std::optional<long> chipGain{};
		if (showdownResult.has_value())
		{
			auto it = showdownResult.value().chipGains.find(playerSlot.getNickname());
			if (it != showdownResult.value().chipGains.end())
			{
				chipGain.emplace(it->second);
			}
		}
		if (chipGain.has_value())
		{
			textColor = TableSlot::TEXT_COLOR::POT_WINNER_COLOR;
			secondLineString += " (+" + std::to_string(chipGain.value()) + ")";
		}
		else if (playerSlot.getNickname() == playerWithCurrentMove)
		{
			textColor = TableSlot::TEXT_COLOR::HAS_MOVE_COLOR;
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

		drawTextAtAnchor(layout, font, fontSize, firstLineAnchor, textColor, firstLineString, Alignment::MIDDLE);
		drawTextAtAnchor(layout, font, fontSize, secondLineAnchor, textColor, secondLineString, Alignment::MIDDLE);

		if (playerSlot.getNickname() == dealerName)
		{
			drawDealerMarker(layout, playerSlot.getDealerMarkerAnchor());
		}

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
		drawTextAtAnchor(layout, font, fontSize, TableSlot::POT_TEXT_ANCHOR, TableSlot::TEXT_COLOR::IN_GAME_COLOR, std::to_string(potChipStack.getAmount()), Alignment::LEFT);
	}

	if (ourCurrentHand.has_value())
	{
		std::array<std::string, 2> ourHandText{ { Hud::LocalHandName::FIRST_LINE, CardFormatter::getHandName(ourCurrentHand.value())}};
		drawLabelWithBackground(layout, font, Hud::LocalHandName::TEXT_SIZE * layout.scale,
			Hud::LocalHandName::NAME_ANCHOR, Hud::LocalHandName::TEXT_COLOR, ourHandText, Hud::LocalHandName::BACKGROUND_COLOR, Hud::LocalHandName::MINIMAL_BACKGROUND, Alignment::RIGHT);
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
	
	drawLabelWithBackground(layout, ImGui::GetFont(), static_cast<float>(Hud::SCORE_TEXT_SIZE*layout.scale), Hud::MIDDLE_HUD_POINT, Hud::SCORE_TEXT_COLOR, 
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
	ourCurrentHand.reset();
	removeAllHighlights();

	if (!showdownResult.has_value())
	{
		highlightOurCurrentHand();
		return;
	}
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

void TableView::highlightOurCurrentHand()
{
	
	bool showOurHighlights{ false };

	auto it{ nickSlotMap.find(ourNickname) };
	std::array<Card, 2> playerLogicalCards{};
	PlayerSlot* pOurSlot{};

	if (it != nickSlotMap.end())
	{
		pOurSlot = &playerSlots[it->second];

		if (!pOurSlot->getHasFolded() && !pOurSlot->getIsOutOfGame())
		{
			playerLogicalCards = pOurSlot->getLogicalCards();

			auto playerFirstCard{ playerLogicalCards[0] };
			auto playerSecondCard{ playerLogicalCards[1] };

			if (playerFirstCard.rank != CardRank::NONE && playerFirstCard.suit != CardSuit::NONE 
				&& playerSecondCard.rank != CardRank::NONE && playerSecondCard.suit != CardSuit::NONE)
			{
				showOurHighlights = true;
			}
		}
	}

	if (showOurHighlights)
	{
		std::vector<Card> visibleCards{};

		for (size_t i{}; i < playerLogicalCards.size(); ++i)
		{
			visibleCards.push_back(playerLogicalCards[i]);
		}
		for (size_t i{}; i < static_cast<size_t>(visibleCommunityCards); ++i)
		{
			visibleCards.push_back(communityCards[i].getCard());
		}

		auto handScore{ HandEvaluator::Evaluate(visibleCards) };

		auto cardsToHighlight{ CardObjectUtils::getCardsToHighlight(handScore) };

		pOurSlot->highlightIfCardOnList(cardsToHighlight);
		highlightIfCommunityCardOnList(cardsToHighlight);

		ourCurrentHand.emplace(handScore.hand);
	}
}
