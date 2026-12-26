/**
 * @file BotPlayerLogic.h
 * @brief File containing declaration of BotPlayerLogic class
 */
#pragma once


#include "player/PlayerLogicParent.h"
#include "manager/BettingRules.h"
#include "manager/TableState.h"
#include <random>
#include <string>
#include <stop_token>

/**
 * @brief Class representing Bot Player
 *
 */
class BotPlayerLogic : public PlayerLogicParent
{
private:
	int aggressiveLevel{};					///< factor that is used in bot's decision making (between 1 and 10)
	std::random_device rd{};				///< used for generating random value
	std::mt19937 gen{};						///< generator for random numbers
	std::stop_token stopToken{};			///< stop_token object

	/**
	* @brief Helper method for bot that calculates amount to raise
	* @param state current state of the table
	* @param possibleOptions legal actions for the bot
	* @param relativeEquity equity that depends on player count
	* @return value that bot will raise to
	*/
	int calculateRaiseAmount(const TableState& state, const BettingRules::AvailableOptions& possibleOptions, double relativeEquity);
public:
	/**
	* @brief Public constructor without specifying aggressiveLevel
	* 
	* @details Instead of manually putting aggressive level, the constructor will randomly choose aggressiveLevel between 1 and 10
	* @param botName name of the bot
	* @param[in] startingChips amount of chips that bot will start with
	* @param stopToken stop_token
	*/
	BotPlayerLogic(const std::string& botName, int startingChips, std::stop_token stopToken);
	
	/**
	* @brief Public constructor with specifying aggressiveLevel
	*
	* @details If the value inside of argument for aggressiveLevel is outside of range [1,10] 
	then it will be randomly generated between those values
	* @param botName name of the bot
	* @param[in] startingChips amount of chips that bot will start with
	* @param stopToken token that stops bot's sleep if game is stopped
	* @param[in] aggressiveLevel aggressive factor of the bot player
	*/
	BotPlayerLogic(const std::string& botName, int startingChips, std::stop_token stopToken, int aggressiveLevel);


	/**
	 * @copydoc PlayerLogicParent::makeDecision(const TableState& state)
	 *
	 */
	PlayerAction makeDecision(const TableState& state) override;


};
