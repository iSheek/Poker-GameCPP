#pragma once
/**
 * @file PauseMenu.h
 * @brief File containing declaration of PauseMenu class
 */

#include "rendering/Framebuffer.h"
#include "rendering/Texture.h"

/**
* @brief Class that represents menu when paused during the game
*/
class PauseMenu
{
public:
	/**
	* @brief Helper enum that indicates whether button from pause menu returns to main menu or resumes the game
	*/
	enum class Action
	{
		NONE,
		RESUME,
		RETURN_TO_MAIN_MENU
	};

private:
	/**
	* @brief Helper enum that indicates what tab of the pause menu is currently shown
	*/
	enum class MenuTab
	{
		MAIN,
		HELP
	};

	MenuTab currentTab{ MenuTab::MAIN };			///< object that indicates what tab pause menu is currently set to

	/**
	* @brief Helper method that draws the main tab of the pause menu
	* @returns Helper enum that tells if user's intent is to resume the game or return to the main menu
	*/
	Action drawMain();

	/**
	* @brief Helper method that draws the help tab of the pause menu
	* @param layout used for scaling from virtual dimensions
	* @param cardsAtlas texture of the cards' atlas
	* @param frameTexture texture of the card's frame
	*/
	void drawHelp(const ViewportLayout& layout, const Texture& cardsAtlas, const Texture& frameTexture);
public:

	/**
	* @brief Method that draws current tab of the pause menu
	* @param layout used for scaling from virtual dimensions
	* @param cardsAtlas texture of the cards' atlas
	* @param frameTexture texture of the card's frame
	* @returns result of the tab
	*/
	Action draw(const ViewportLayout& layout, const Texture& cardsAtlas, const Texture& frameTexture);

	/**
	* @brief Method that resets the current tab to default one (MAIN)
	*/
	void resetToMainTab()
	{
		currentTab = MenuTab::MAIN;
	}
};