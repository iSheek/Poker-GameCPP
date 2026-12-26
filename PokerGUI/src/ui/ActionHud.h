#pragma once

/**
* @file ActionHud.h
* @brief File containing declaration of ActionHud class
*/
#include "GameEvents.h"
#include "rendering/Framebuffer.h"
#include "manager/BettingRules.h"

#include <optional>


/**
* @brief Class that takes care of drawing and handling inputs for the hud when player can take action
*/
class ActionHud
{
private:
	/**
	* @brief Helper enum for representing which of the two action huds should be displayed
	*/
	enum class HudMode
	{
		CHOOSE_ACTION,
		SET_RAISE
	};

	HudMode hudMode{HudMode::CHOOSE_ACTION};			///< which hud mode should be displayed
	int putInValue{};									///< value shown when drawn hud is for setting raise, it means how much we add, the library receives how much we added + our current bet
	std::optional<double> remainingTime{};				///< remaining time left to make move (if in multiplayer)
	bool hasTimeLimit{ false };							///< flag that indicates if there will be time limit

	/**
	* @brief Helper method that draws options when hud is in CHOOSE_ACTION mode
	* @param actionRequest optional of the event for ActionRequest
	* @param options possible options for the player
	*/
	void drawChooseAction(std::optional<ActionRequestEvent>& actionRequest, const BettingRules::AvailableOptions& options);

	/**
	* @brief Helper method that draws options and slider when hud is in SET_RAISE mode
	* @param actionRequest optional of the event for the ActionRequest
	* @param options possible options for the player (used for getting minimum and maximum raise)
	* @param layout layout used for getting real dimensions of the window
	*/
	void drawSetRaise(std::optional<ActionRequestEvent>& actionRequest, const BettingRules::AvailableOptions& options, const ViewportLayout& layout);

	/**
	* @brief Helper method that sets action promise's value and resets optional of the action's request
	* @param actionRequest optional of the event for the ActionRequest
	* @param playerAction action that will be put into promise
	*/
	void sendAction(std::optional<ActionRequestEvent>& actionRequest, const PlayerAction& playerAction);
public:
	ActionHud() = default;

	/**
	* @brief Method that resets the mode to the CHOOSE_ACTION and shown value to the possible minimum, it's called by visitor during ActionRequestEvent
	* @param actionRequest event for ActionRequest
	*/
	void newActionRequest(const ActionRequestEvent& actionRequest);

	/**
	* @brief Method that draws the Action HUD
	* @details if there is no request then nothing will be drawn, after clicking action promise is fulfilled and clears optional
	* @param layout layout used for getting real dimensions of the window
	* @param actionRequest optional of the event for ActionRequest
	*/
	void draw(const ViewportLayout& layout, std::optional<ActionRequestEvent>& actionRequest);

	/**
	* @brief Method that updates the remaining time and if there is no remaining time sends check (if possible) or fold
	* @param deltaTime delta of time
	* @param actionRequest optional of the event for ActionRequest
	*/
	void update(double deltaTime, std::optional<ActionRequestEvent>& actionRequest);

	void drawTimer(const ViewportLayout& layout);

	/**
	* @brief Setter of the hasTimeLimit flag
	* @param hasLimit true if there is a time limit for the move
	*/
	void setHasTimeLimit(bool hasLimit)
	{
		hasTimeLimit = hasLimit;
		remainingTime.reset();
	}
};