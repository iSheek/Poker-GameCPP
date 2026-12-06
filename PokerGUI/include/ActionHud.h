#pragma once

/**
* @file ActionHud.h
* @brief File containing declaration of ActionHud class
*/
#include "GameEvents.h"
#include "Framebuffer.h"
#include "BettingRules.h"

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
	*/
	void drawSetRaise(std::optional<ActionRequestEvent>& actionRequest, const BettingRules::AvailableOptions& options);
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
};