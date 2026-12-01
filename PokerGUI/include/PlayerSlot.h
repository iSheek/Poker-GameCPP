#pragma once

/**
* @file PlayerSlot.h
* @brief File containing declaration of PlayerSlot class
*/

#include "SpriteRenderer.h"
#include "ChipStack.h"
#include "CardObject.h"
#include "Texture.h"

#include <glm/glm.hpp>
#include <string>
#include <array>

/**
* @brief Class representing a slot for the player
*/
class PlayerSlot
{
private:
	std::string nickname{};						///< nickname of the player
	glm::vec2 baseTablePosition{};				///< base position from which every player's sprite will be calculated
	ChipStack playerStack;						///< player's current chips stack
	ChipStack playerBetStack;					///< player's current bet stack
	std::array<CardObject, 2> playerCards;		///< player's cards

	bool isOutOfGame{};							///< flag if player is not playing (e.g he lost all chips)
	bool hasFolded{};							///< flag if player has folded
	bool hasCards{};							///< flag if player has his cards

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

	// TODO FOR TESTING ONLY
	// ====================================
	void setPlayerStackAmount(int amount)
	{
		this->playerStack.setAmount(amount);
	}

	void setPlayerBetStackAmount(int amount)
	{
		this->playerBetStack.setAmount(amount);
	}

	void setHasCards(bool hasCards)
	{
		this->hasCards = hasCards;
	}
	// ====================================
};