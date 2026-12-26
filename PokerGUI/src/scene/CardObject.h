#pragma once

/**
* @file CardObject.h 
* @brief File containing declaration of CardObject class
*/

#include "scene/SceneObject.h"
#include "rendering/SpriteRenderer.h"
#include "cards/Cards.h"
#include "hand/HandScore.h"

#include <vector>

namespace CardObjectUtils
{
	/**
	* @brief Helper function that builds and returns SpriteDrawData of the card
	* @param textureAtlas atlas of the card's textures
	* @param position of the card
	* @return SpriteDrawData object of the card with calculated position
	*/
	SpriteDrawData buildCardDrawData(const Texture& textureAtlas, glm::vec2 position);

	/**
	* @brief Helper function that returns vector containing cards to highlight (only cards that are used in hand, kickers are excluded)
	* @param handScore HandScore object containing what cards were used in hand
	* @return vector containing logic cards that will be highlighted
	*/
	std::vector<Card> getCardsToHighlight(const HandScore& handScore);

	/**
	* @brief Helper function that gets UVRect from the atlas of the desired card
	* @details If CardSuit is None then it will always be hidden
	* @param card which card's UVRect we want
	* @param isHidden should the UVRect be of the hidden card
	* @return glm::vec4 of mapped UVRect for the desired card
	*/
	glm::vec4 getAtlasMappedUVRect(const Card& card, bool isHidden = false);
}

/**
* @brief Class representing a single card in the scene
*/
class CardObject : public SceneObject
{
private:
	Card card{};						///< which card is this object representing
	bool isHighlighted{ false };		///< flag whether this object will be highlighted
	bool isHidden{ false };				///< flag whether this card should be face down
	const Texture& frameTexture;		///< texture of the frame (for highlight)

	/**
	* @brief Helper method that gets SpriteDrawData for the frame
	* @return SpriteDrawData of the frame
	*/
	SpriteDrawData getFrameDrawData() const;

public:
	/**
	* @brief Main constructor of the class
	* @details It calls constructor of the main class @see SceneObject::SceneObject
	* @param spriteData data of the sprite
	* @param card which card will this object represent
	* @param frameTexture texture of the frame
	*/
	CardObject(const SpriteDrawData& spriteData, const Card& card, const Texture& frameTexture);

	/**
	* @copydoc SceneObject::appendSprites
	*/
	void appendSprites(std::vector<SpriteDrawData>& allSpritesData) const override;

	/**
	* @brief Setter of isHidden flag
	* @param isHidden Is the card face down
	*/
	void setIsHidden(bool isHidden)
	{
		this->isHidden = isHidden;
	}

	/**
	* @brief Setter of isHighlighted flag
	* @param isHighlighted Is the card highlighted
	*/
	void setIsHighlighted(bool isHighlighted)
	{
		this->isHighlighted = isHighlighted;
	}

	/**
	* @brief Explicit default destructor
	* @details Explicitly wrote with override to make sure that base class destructor is virtual
	*/
	~CardObject() override = default;


	/**
	* @brief Setter of the card
	* @param card the card it will be set to
	*/
	void setCard(const Card& card)
	{
		this->card = card;
	}

	/**
	* @brief Getter of the logical card
	* @return struct of the logical card
	*/
	Card getCard() const
	{
		return card;
	}
};