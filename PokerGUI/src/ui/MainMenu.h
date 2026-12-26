#pragma once
/**
 * @file MainMenu.h
 * @brief File containing declaration of MainMenu class and its helper struct
 */

#include "utils/LibConstants.h"
#include "rendering/Framebuffer.h"
#include "GUIConstants.h"
#include "app/GameSettings.h"

#include <string>


/**
* @brief Helper struct used for returning results of clicked button from the menu
*/
struct MenuResult
{
	/**
	* @brief Enum that tells what action comes from a menu
	*/
	enum class Action
	{
		NONE,					///< nothing starts 
		START,					///< game starts
		EXIT,					///< when quitting application
		TOGGLE_FULLSCREEN,		///< when toggling fullscreen
		SET_RESOLUTION			///< when changing resolution
	};

	Action action{Action::NONE};												///< which action come from menu
	GameSettings settings{};													///< settings of the game (used when game starts)
	int resolutionMultiplier{GUIConstants::DEFAULT_RESOLUTION_MULTIPLIER};		///< multiplier of the window (for the virtual resolution)
};

/**
* @brief Class that represents Main Menu
*/
class MainMenu
{
private:

	/**
	* @brief Helper enum signaling which option from the menu is currently shown
	*/
	enum class MenuTab
	{
		MAIN,
		SINGLEPLAYER,
		CHOOSE_MULTIPLAYER,
		HOST,
		JOIN,
		SETTINGS
	};

	char nicknameBuffer[LibConstants::MAX_NICK_LENGTH + 1]{"NICKNAME"};				///< buffer of the input for the nickname
	char addressBuffer[GUIConstants::ADDRESS_BUFFER_SIZE]{};						///< buffer of the input for the address
	int chosenPlayerCount{3};														///< how many players are chosen (includes host)
	int chosenBotCount{ 2 };														///< how many bots are chosen (includes only amount of bots, so host is excluded)
	int chosenStartingChips{1000};													///< how many chips every player will get at the start
	int chosenPort{3000};															///< what port will be used for connecting

	MenuTab currentTab{MenuTab::MAIN};												///< current tab of the main menu

	int chosenResolutionMultiplier{ GUIConstants::DEFAULT_RESOLUTION_MULTIPLIER };	///< chosen resolution multiplier of the window (in relation to virtual resolution)
																		
	std::string errorMessage{};														///< message used when something inputted is invalid

	/**
	* @brief Helper method that draws options from the main tab of the main menu
	* @returns result of the tab
	*/
	MenuResult drawMain();
	/**
	* @brief Helper method that draws options from the singleplayer tab of the main menu
	* @returns result of the tab
	*/
	MenuResult drawSingleplayer();
	/**
	* @brief Helper method that draws options from the multiplayer tab of the main menu
	* @returns result of the tab
	*/
	MenuResult drawChooseMultiplayer();
	/**
	* @brief Helper method that draws options from the host tab of the main menu
	* @returns result of the tab
	*/
	MenuResult drawHost();
	/**
	* @brief Helper method that draws options from the join tab of the main menu
	* @returns result of the tab
	*/
	MenuResult drawJoin();
	/**
	* @brief Helper method that draws options from the settings tab of the main menu
	* @param isFullscreen flag if window is fullscreen
	* @returns result of the tab
	*/
	MenuResult drawSettings(bool isFullscreen);
public:
	/**
	* @brief Method that draws current tab of the main menu
	* @param layout used for scaling from virtual dimensions
	* @param isFullscreen flag if window is fullscreen
	* @returns result of the tab
	*/
	MenuResult draw(const ViewportLayout& layout, bool isFullscreen);
};