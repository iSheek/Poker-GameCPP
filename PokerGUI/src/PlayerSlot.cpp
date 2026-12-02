/**
* @file PlayerSlot.cpp
* @brief File containing definition of PlayerSlot class' methods
*/

#include "PlayerSlot.h"

#include "GUIConstants.h"

#include <cmath>
#include <algorithm>
#include <cassert>

using namespace GUIConstants;

namespace
{
	/**
	* @brief Helper function that gets direction to where player's stacks should be moved
	* @param slotCenter base center of the slot
	* @return direction from slot center to table's center
	*/
	glm::vec2 getDirectionToTableCenter(glm::vec2 slotCenter)
	{
		assert(glm::length(TableSlot::CENTER_OF_TABLE - slotCenter) > 0);

		glm::vec2 dir{ glm::normalize(TableSlot::CENTER_OF_TABLE - slotCenter) };

		return dir;
	}

	/**
	* @brief Helper function that gets center point of the next box
	* @details we are counting inside t = min(hx / |dx|, hy / |dy|) where h is sum of halves of starting box and stack box 
	* from there both boxes are touching each other so we add a gap, member with 0 is skipped, another box has always 
	* size of the biggest ChipStack
	* @param startingBoxCenter center of the starting box (another center is relative to it)
	* @param direction direction from slot center to table's center
	* @param halfStartingBoxSize half of the starting box's size
	* @return center of the next box
	*/
	glm::vec2 getNextBoxCenter(glm::vec2 startingBoxCenter, glm::vec2 direction, glm::vec2 halfStartingBoxSize)
	{
		assert(glm::length(direction) > 0);

		float t{};

		glm::vec2 combinedHalfSize{halfStartingBoxSize.x + (TableSlot::Chipstacks::STACK_BOX_WIDTH / 2.0f),
		halfStartingBoxSize.y + (TableSlot::Chipstacks::STACK_BOX_HEIGHT / 2.0f)};

		if (direction.x == 0 && direction.y != 0)
		{
			t = combinedHalfSize.y / std::abs(direction.y);
		}
		else if (direction.y == 0 && direction.x != 0)
		{
			t = combinedHalfSize.x / std::abs(direction.x);
		}
		else
		{
			t = std::min(combinedHalfSize.x / std::abs(direction.x),
				combinedHalfSize.y / std::abs(direction.y));
		}

		glm::vec2 position{ startingBoxCenter + direction * (t + TableSlot::Chipstacks::STACK_BOX_GAP) };

		return position;
	}

	/**
	* @brief Helper function that gets SpriteDrawData of the chipTexture with rounded center of the box
	* @param chipTexture texture of the chip
	* @param boxCenter center of the bet stack box or chip stack box
	* @return SpriteDrawData of the chip with rounded center
	*/
	SpriteDrawData getDrawData(const Texture& chipTexture, glm::vec2 boxCenter)
	{
		glm::vec2 position{ glm::round(boxCenter - TableSlot::Chipstacks::STACK_BOX_CENTER_OFFSET) };
		return SpriteDrawData
		{
			.texture = chipTexture,
			.position = position,
			.size = glm::vec2(SpriteConstants::CHIP_WIDTH_FROM_TEXTURE, SpriteConstants::CHIP_HEIGHT_FROM_TEXTURE),
			.rotation = 0.0f,
			.UVrect = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f),
			.multiplier = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f),
			.useWhiteException = true
		};
	}

	/**
	* @brief Helper function that gets center of the stack
	* @param slotCenter center of the box for slot
	* @return Unrounded center position of the stack
	*/
	glm::vec2 getBetStackCenter(glm::vec2 slotCenter)
	{
		glm::vec2 dir{ getDirectionToTableCenter(slotCenter) };

		glm::vec2 nextCenter{ getNextBoxCenter(slotCenter, dir, glm::vec2(TableSlot::WIDTH/2.0f, TableSlot::HEIGHT/2.0f)) };

		return nextCenter;
	}

	///**
	//* @brief Helper function that gets center of the bet stack
	//* @param slotCenter center of the box for slot
	//* @return Unrounded center position of the bet stack
	//*/
	//glm::vec2 getBetCenter(glm::vec2 slotCenter)
	//{
	//	glm::vec2 dir{ getDirectionToTableCenter(slotCenter) };

	//	glm::vec2 center{ getStackCenter(slotCenter) };

	//	glm::vec2 nextCenter{ getNextBoxCenter(center, dir, glm::vec2(TableSlot::Chipstacks::STACK_BOX_WIDTH / 2.0f, TableSlot::Chipstacks::STACK_BOX_HEIGHT / 2.0f)) };

	//	return nextCenter;
	//}

	/**
	* @brief Helper function that builds and returns SpriteDrawData of the card
	* @param textureAtlas atlas of the card's textures
	* @param slotCenter center of the box for the player's cards
	* @param cardNumber which card to get SpriteDrawData (either 1 or 2)
	* @return SpriteDrawData object of the card with calculated position
	*/
	SpriteDrawData buildPlayerCardDrawData(const Texture& textureAtlas, glm::vec2 slotCenter, int cardNumber)
	{
		glm::vec2 position{ TableSlot::getCardCenter(slotCenter, cardNumber) };

		return SpriteDrawData
		{
			.texture = textureAtlas,
			.position = position,
			.size = glm::vec2(SpriteConstants::CARD_CELL_WIDTH, SpriteConstants::CARD_CELL_HEIGHT),
			.rotation = 0.0f,
			.UVrect = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f)
		};
	}
}

PlayerSlot::PlayerSlot(glm::vec2 basePosition, const std::string& nickname, const Texture& chipTexture, const Texture& cardTexture, const Texture& cardFrameTexture) :
	nickname(nickname), baseTablePosition(basePosition),
	playerBetStack{ getDrawData(chipTexture, getBetStackCenter(basePosition)),0 },
	playerCards{
	CardObject{ buildPlayerCardDrawData(cardTexture, basePosition, 1), Card{}, cardFrameTexture },
	CardObject{ buildPlayerCardDrawData(cardTexture, basePosition, 2), Card{}, cardFrameTexture } } 
{}

void PlayerSlot::appendSprites(std::vector<SpriteDrawData>& allSpritesData) const
{
	if (isOutOfGame) return;

	playerBetStack.appendSprites(allSpritesData);
	if (hasCards && !hasFolded)
	{
		for (const auto& c : playerCards)
		{
			c.appendSprites(allSpritesData);
		}
	}
}

void PlayerSlot::updateSlot(const PublicPlayerInfo& playerInfo)
{
	assert(nickname == playerInfo.name);
	playerBetStack.setAmount(playerInfo.currentBet);
	hasFolded = playerInfo.hasFolded;
	chipsAmount = playerInfo.chips;
}