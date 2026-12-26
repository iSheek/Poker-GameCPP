/**
 * @file ConsolePlayerChannel.h
 * @brief File containing declaration of ConsolePlayerChannel class
 */
#pragma once

#include "interfaces/IPlayerChannel.h"
#include "player/PlayerAction.h"
#include "player/PlayerState.h"
#include "manager/TableState.h"
#include "hand/HandScore.h"
#include <string>
#include <string_view>
#include <fstream>

#include <vector>

/**
 * @brief Class handling game input and output via the system console
 * @details Implements the IPlayerChannel interface to provide a text-based UI,
 * using ANSI escape sequences for positioning and graphics.
 */
class ConsolePlayerChannel : public IPlayerChannel
{
private:

	/**
	 * @brief Method that asks user for value to raise
	 * @details It validates the input and allows user to go back when they enter 0
	 * @param[in] tableState current table's state
	 * @param[in] playerState current player's state
	 * @param[in] xPlacement x coordinate for console to print
	 * @param[in] yPlacement y coordinate for console to print
	 * @return value from user to raise to
	 */
	int askForValueToRaise(const TableState& tableState, const PlayerState& playerState, int xPlacement, int yPlacement);

	std::vector<std::string> uiLogs{}; ///< Vector holding the log messages to display

	std::ofstream logFile{}; ///< Output file stream for logging

	/**
	 * @brief Adds a message to the UI logs
	 * @param message The message to log
	 */
	void addLog(std::string_view message);


	/**
	 * @brief Converts a PlayerAction to its string representation
	 * @param action The action to convert
	 * @return String describing the action
	 */
	std::string actionToString(PlayerAction action);


public:
	/**
	 * @brief Constructor for ConsolePlayerChannel
	 */
	ConsolePlayerChannel();

	/**
	 * @brief Destructor for ConsolePlayerChannel
	 */
	~ConsolePlayerChannel();

	/** @copydoc IInputHandler::requestAction */
	PlayerAction requestAction(const TableState& tableState, const PlayerState& playerState) override;

	/** @copydoc IOutputHandler::renderTable */
	void renderTable(const TableState& tableState, const std::vector<PublicPlayerInfo>& publicPlayersInfo) override;

	/** @copydoc IOutputHandler::onPlayerAction */
	void onPlayerAction(const std::string& playerName, const PlayerAction& action) override;

	/** @copydoc IOutputHandler::onShowdown */
	void onShowdown(const ShowdownResult& showdownResult) override;
};