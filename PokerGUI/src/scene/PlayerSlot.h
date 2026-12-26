#pragma once

/**
* @file PlayerSlot.h
* @brief File containing declaration of PlayerSlot class
*/

#include "rendering/SpriteRenderer.h"
#include "scene/ChipStack.h"
#include "cards/Cards.h"
#include "scene/CardObject.h"
#include "rendering/Texture.h"
#include "player/PublicPlayerInfo.h"
#include "player/PlayerAction.h"

#include <glm/glm.hpp>
#include <algorithm>
#include <string>
#include <array>
#include <optional>
#include <vector>

/**
* @brief Class representing a slot for the player
*/
class PlayerSlot
{
private:
	std::string nickname{};						///< nickname of the player
	glm::vec2 baseTablePosition{};				///< base position from which every player's sprite will be calculated
	int chipsAmount{};							///< player's current owned chips
	ChipStack playerBetStack;					///< player's current bet stack
	std::array<CardObject, 2> playerCards;		///< player's cards

	bool isOutOfGame{};							///< flag if player is not playing (e.g he lost all chips)
	bool hasFolded{};							///< flag if player has folded
	bool hasCards{};							///< flag if player has his cards
	std::optional<PlayerAction> lastAction{};	///< object containing last action or empty if there were no action in current round yet

public:
	/**
	* @brief Main constructor of the class
	* @param basePosition position of the slot
	* @param nickname nick of the player
	* @param chipTexture texture of the chip
	* @param cardTexture texture of the card
	* @param cardFrameTexture texture of the card's frame
	*/
	PlayerSlot(glm::vec2 basePosition, const std::string& nickname, const Texture& chipTexture, const Texture& cardTexture, const Texture& cardFrameTexture);

	/**
	* @brief Method that appends all sprites from player to vector of sprites
	* @param allSpritesData vector containing all sprites to be drawn
	*/
	void appendSprites(std::vector<SpriteDrawData>& allSpritesData) const;


	/**
	* @brief Method that gives player backs of the cards and sets up a flag that he has cards
	*/
	void giveCardBacks()
	{
		playerCards[0].setCard(Card{});
		playerCards[1].setCard(Card{});
		hasCards = true;	
	}

	/**
	* @brief Setter of the cards for the player
	* @param cards array of cards
	*/
	void setRealCards(const std::array<Card, 2>& cards)
	{
		playerCards[0].setCard(cards[0]);
		playerCards[1].setCard(cards[1]);
		hasCards = true;
	}

	/**
	* @brief Method that sets hasCards flag to false
	*/
	void clearCards()
	{
		hasCards = false;
	}

	/**
	* @brief Method that gets info from PublicPlayerInfo and puts its data into this object
	* @param playerInfo PublicPlayerInfo object containing all visible info for the player
	*/
	void updateSlot(const PublicPlayerInfo& playerInfo);


	/**
	* @brief Setter of isOutOfGame
	* @param isOut true/false if player is out of the game
	*/
	void setOutOfGame(bool isOut)
	{
		isOutOfGame = isOut;
	}

	/**
	* @brief Getter of nickname
	* @return const reference of the nickname
	*/
	const std::string& getNickname() const
	{
		return nickname;
	}

	/**
	* @brief Getter of current chips
	* @return amount of player's chips
	*/
	int getChipsAmount() const
	{
		return chipsAmount;
	}

	/**
	* @brief Getter of the text anchor
	* @param lineNumber from which line we want an anchor (starts from 1, and can't be bigger than MAX_TEXT_LINES)
	* @return vec2 in virtual dimension of text anchor
	*/
	glm::vec2 getTextAnchor(int lineNumber) const
	{
		assert(lineNumber <= GUIConstants::TableSlot::MAX_TEXT_LINES);
		return GUIConstants::TableSlot::getTextAnchor(baseTablePosition, lineNumber);
	}

	/**
	* @brief Getter of the flag isOutOfGame
	* @return true if player is out of the game
	*/
	bool getIsOutOfGame() const
	{
		return isOutOfGame;
	}

	/**
	* @brief Getter of the flag hasFolded
	* @return true if player has folded
	*/
	bool getHasFolded() const
	{
		return hasFolded;
	}

	/**
	* @brief Getter of the current player's bet
	* @return current amount of bet
	*/
	int getCurrentBet() const
	{
		return playerBetStack.getAmount();
	}

	/**
	* @brief Setter of the optional for the last action
	* @param action PlayerAction that will be put inside the object
	*/
	void setLastAction(const PlayerAction& action)
	{
		lastAction.emplace(action);
	}

	/**
	* @brief Method that clears object holding last action
	*/
	void clearLastAction()
	{
		lastAction.reset();
	}

	/**
	* @brief Getter of the last player's action
	* @return optional PlayerAction object containing last action (or empty if there were no action in this round)
	*/
	std::optional<PlayerAction> getLastAction() const
	{
		return lastAction;
	}

	/**
	* @brief Getter of the label anchor
	* @return vec2 in virtual dimension of anchor for the label of the action
	*/
	glm::vec2 getLabelAnchor() const
	{
		return GUIConstants::TableSlot::getCardsPlacementCenter(baseTablePosition);
	}

	/**
	* @brief Method that removes highlights from all player's cards
	*/
	void removeHighlightsFromCards()
	{
		for (auto& card : playerCards )
		{
			card.setIsHighlighted(false);
		}
	}


	/**
	* @brief Method that highlights cards that are found in the vector of cards
	* @param cardsToHighlight vector containing logical cards to highlight
	*/
	void highlightIfCardOnList(const std::vector<Card>& cardsToHighlight)
	{
		for (auto& playerCard : playerCards)
		{
			auto it{ std::find(cardsToHighlight.begin(), cardsToHighlight.end(), playerCard.getCard()) };
			if (it != cardsToHighlight.end())
			{
				playerCard.setIsHighlighted(true);
			}
		}
	}

	/**
	* @brief Getter of the anchor for the dealer's marker
	* @return vec2 in virtual dimension of anchor for the dealer's marker
	*/
	glm::vec2 getDealerMarkerAnchor() const
	{
		return GUIConstants::TableSlot::getDealerMarkerAnchor(baseTablePosition);
	}

	/**
	* @brief Getter of the logical cards of the player
	* @return array of both player's logical cards
	*/
	std::array<Card, 2> getLogicalCards() const
	{
		return { {playerCards[0].getCard(), playerCards[1].getCard()}};
	}

	/**
	* @brief Method that clears player's bet stack
	*/
	void clearBet()
	{
		playerBetStack.setAmount(0);
	}
};