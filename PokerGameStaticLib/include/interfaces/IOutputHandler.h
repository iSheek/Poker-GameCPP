/**
 * @file IOutputHandler.h
 * @brief File containing declaration of IOutputHandler interface
 */
#pragma once

#include "cards/Cards.h"
#include "hand/HandScore.h"
#include "player/PlayerAction.h"
#include "manager/TableState.h"
#include "player/PublicPlayerInfo.h"
#include "manager/ShowdownResult.h"
#include <vector>
#include <memory>
#include <string>
#include <string_view>

/**
 * @brief Interface for handling game output and rendering
 */
class IOutputHandler
{
public:
	/**
	 * @brief Callback for when a player performs an action
	 * @param playerName Name of the player
	 * @param action The action performed
	 */
	virtual void onPlayerAction(const std::string& playerName, const PlayerAction& action) = 0;

	/**
	 * @brief Callback for the showdown phase
	 * @param showdownResult struct containing information about every pot and its winners, the list of players' hands is empty if every player folded, 
	 * the flag tells whether there was any evaluation
	 */
	virtual void onShowdown(const ShowdownResult& showdownResult) = 0;

	/**
	 * @brief Renders the current state of the table and players
	 * @param tableState Current state of the table
	 * @param publicPlayersInfo Publicly visible information about all players
	 */
	virtual void renderTable(const TableState& tableState, const std::vector<PublicPlayerInfo>& publicPlayersInfo) = 0;

	/**
	 * @brief Virtual destructor
	 */
	virtual ~IOutputHandler() = default;
};