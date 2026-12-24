/**
 * @file BotPlayerLogic.cpp
 * @brief File containing definition of BotPlayerLogic methods
 */

#include "BotPlayerLogic.h"
#include "ActionFormatter.h"
#include "BettingRules.h"
#include "CardFormatter.h"
#include "HandEvaluator.h"
#include "MonteCarlo.h"
#include <random>
#include <algorithm>
#include <chrono>
#include <thread>
#include <fstream>
#include <exception>
#include <string>
#include <filesystem>
#include <array>
#include <iostream>

constexpr int smallestChip = 10;

constexpr int MIN_BOT_LEVEL{ 1 };
constexpr int MAX_BOT_LEVEL{ 10 };

constexpr int RAISE_BUCKETS_COUNT{ 3 };
constexpr std::array<double, RAISE_BUCKETS_COUNT> RAISE_BUCKETS_MULTIPLIERS{0.5, 1.0, 2.0};

constexpr std::array<double, RAISE_BUCKETS_COUNT> RAISE_BUCKETS_WEIGHTS{ 2.0, 4.0, 3.0 };
static_assert(RAISE_BUCKETS_COUNT == 3);

constexpr std::array<double, (MAX_BOT_LEVEL - MIN_BOT_LEVEL+1)> BASE_RAISE_CHANCE
{
	0.05, 0.08, 0.12, 0.18, 0.24, 0.27, 0.3, 0.35, 0.45, 0.5
};

// time in ms
constexpr int MIN_TIME{ 800 };
constexpr int MAX_TIME{ 2500 };

constexpr int RAISE_INDEX{0};
constexpr int CALL_OR_CHECK_INDEX{1};
constexpr int FOLD_INDEX{ 2 };

BotPlayerLogic::BotPlayerLogic(const std::string& botName, int startingChips, std::stop_token stopToken) : PlayerLogicParent(startingChips), gen(rd()), stopToken(stopToken)
{
	std::uniform_int_distribution<> dist(MIN_BOT_LEVEL, MAX_BOT_LEVEL);
	this->aggressiveLevel = dist(gen);

    this->setPlayerName(botName);
}

BotPlayerLogic::BotPlayerLogic(const std::string& botName, int startingChips, std::stop_token stopToken, int aggressiveLevel) : PlayerLogicParent(startingChips), gen(rd()), stopToken(stopToken)
{
	if (aggressiveLevel >= MIN_BOT_LEVEL && aggressiveLevel <= MAX_BOT_LEVEL)
	{
		this->aggressiveLevel = aggressiveLevel;
	}

	else
	{
		std::uniform_int_distribution<> dist(MIN_BOT_LEVEL, MAX_BOT_LEVEL);
		this->aggressiveLevel = dist(gen);
	}

    this->setPlayerName(botName);
}

int BotPlayerLogic::calculateRaiseAmount(const TableState& state, const BettingRules::AvailableOptions& possibleOptions, double relativeEquity)
{
	double harshness{ (std::clamp(relativeEquity / 2.0, 0.0, 1.0) + ((static_cast<double>(aggressiveLevel - MIN_BOT_LEVEL)) / (MAX_BOT_LEVEL - MIN_BOT_LEVEL))) / 2.0 };

	std::discrete_distribution<> raiseBucketDistribution({ RAISE_BUCKETS_WEIGHTS[0] * (1.5 - harshness), RAISE_BUCKETS_WEIGHTS[1], RAISE_BUCKETS_WEIGHTS[2] * (0.5 + harshness) });
	double multiplier{ RAISE_BUCKETS_MULTIPLIERS[raiseBucketDistribution(gen)] };

	std::uniform_real_distribution<> d(0.8, 1.2);

	double amount{ state.currentPot * multiplier * d(gen) };
	
	int raiseAmount{ static_cast<int>(amount) + state.currentHighestBet };
	
	raiseAmount -= raiseAmount % smallestChip;

	raiseAmount = std::clamp(raiseAmount, possibleOptions.minRaiseTo, possibleOptions.maxRaiseTo);
	return raiseAmount;
}

PlayerAction BotPlayerLogic::makeDecision(const TableState& state)
{
	auto beforeTime{ std::chrono::steady_clock::now()};

	double raiseChance{ BASE_RAISE_CHANCE[aggressiveLevel-MIN_BOT_LEVEL] };
	double restChance{ 1.0 - raiseChance };
	
	double foldChance{ 1.0 / 3 * restChance };
	double callOrCheckChance{ 2.0 / 3 * restChance };


	double equity{ MonteCarlo::getOutcomes(getPlayerCards(), state.communityCards, state.playersInRound-1, gen).getEquity() };
	double relativeEquity{ equity * (state.playersInRound)};
	double cost{ static_cast<double>(std::min(state.amountToCall, getChips())) };
	double price{};
	if (cost == 0.0)
	{
		price = 0.0;
	}
	else
	{
		price = cost / (state.currentPot + cost);
	}

	if (relativeEquity > 1.5)
	{
		callOrCheckChance += 1.0 / 2 * foldChance;
		raiseChance += 1.0 / 2 * foldChance;
		foldChance = 0.0;
	}
	else if (relativeEquity < 0.6 || equity < price)
	{
		double foldDiff{ foldChance * 0.5 };

		double took{ std::min(raiseChance, foldDiff) };

		foldChance += took;
		raiseChance -= took;

		double callBefore{ callOrCheckChance };
		if (equity < price)
		{
			callOrCheckChance *= equity / price;
		}
		else
		{
			callOrCheckChance *= 0.4;
		}
		foldChance += (callBefore - callOrCheckChance);
		
		double raiseDiff{ raiseChance - (raiseChance * (1.0 - price)) };
		raiseChance *= (1.0 - price);

		foldChance += raiseDiff;

	}
	else if (relativeEquity > 1.0)
	{
		double diff{ raiseChance * 0.5 };
		raiseChance *= 1.5;
		callOrCheckChance -= 2.0 / 3 * diff;
		foldChance -= 1.0 / 3 * diff;
	}


	if (equity > price)
	{
		double lastFoldChance{ foldChance };
		foldChance *= price / equity;
		callOrCheckChance += (lastFoldChance - foldChance);
	}

	auto possibleOptions{ BettingRules::getPossibleOptions(state, getPlayerState()) };

	auto checkIt{ std::find(possibleOptions.actions.begin(), possibleOptions.actions.end(), ActionType::CHECK) };
	bool hasCheck{ false };

	if (checkIt != possibleOptions.actions.end())
	{
		callOrCheckChance += foldChance;
		foldChance = 0.0;
		hasCheck = true;
	}

	auto raiseIt{ std::find(possibleOptions.actions.begin(), possibleOptions.actions.end(), ActionType::RAISE) };

	if (raiseIt == possibleOptions.actions.end())
	{
		callOrCheckChance += raiseChance;
		raiseChance = 0.0;
	}

	assert((callOrCheckChance + foldChance + raiseChance) > 0.0);
	assert(callOrCheckChance >= 0.0 && foldChance >= 0.0 && raiseChance >= 0.0);
	std::discrete_distribution<> decisionDistribution({raiseChance, callOrCheckChance, foldChance });

	int actionIndex{ decisionDistribution(gen) };

	PlayerAction action{};

	if (actionIndex == RAISE_INDEX)
	{
		action.actionType = ActionType::RAISE;
		action.amount = calculateRaiseAmount(state, possibleOptions, relativeEquity);
	}
	else if (actionIndex == CALL_OR_CHECK_INDEX)
	{
		if (hasCheck)
		{
			action.actionType = ActionType::CHECK;
		}
		else
		{
			action.actionType = ActionType::CALL;
		}
	}
	else
	{
		action.actionType = ActionType::FOLD;
	}

	std::uniform_int_distribution<> dist(MIN_TIME, MAX_TIME);
	int timeToThink{dist(gen)}; // ms

	auto term{ beforeTime + std::chrono::milliseconds(timeToThink) };

	while (std::chrono::steady_clock::now() < term && !stopToken.stop_requested())
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(50));
	}

#ifndef NDEBUG
	std::cout << "\n===================================================================\n";
	std::cout << "NAME: " << this->getPlayerName() << '\n';
	std::cout << "AGGRESSIVE LEVEL: " << this->aggressiveLevel << '\n';
	std::cout << "STARTING CARDS: " << CardFormatter::getCardName(this->getPlayerCards()[0]).wholeCardString() << ", " << CardFormatter::getCardName(this->getPlayerCards()[1]).wholeCardString() << '\n';
	std::cout << "EQUITY: " << equity << '\n';
	std::cout << "RELATIVE EQUITY: " << relativeEquity << '\n';
	std::cout << "PRICE: " << price << '\n';
	std::cout << "WEIGHTS: " << "F: " << foldChance << ", " << "C: " << callOrCheckChance << ", " << "R: " << raiseChance << '\n';
	std::cout << "ACTION: " << ActionFormatter::getStringFromAction(action.actionType) << '\n';
	std::cout << "RAISE AMOUNT: " << action.amount << '\n';
	std::cout << "\n===================================================================\n";
#endif 



	return action;
}
