#pragma once
/**
* @file MonteCarlo.h
* @brief File containing declaration of MonteCarlo namespace
*/

#include "cards/Cards.h"

#include <array>
#include <vector>
#include <random>

namespace MonteCarlo
{
#ifndef NDEBUG
	inline constexpr int SAMPLE_COUNT{ 500 };		// constant sample count
#else
	inline constexpr int SAMPLE_COUNT{ 5000 };		// constant sample count
#endif

	/**
	* @brief Struct that contains count of all outcomes from simulation
	*/
	struct OutcomeCount
	{
		int wins{};		///< number of wins
		int ties{};		///< number of ties
		int losses{};	///< number of losses
		
		/**
		* @brief Helper function that returns equity of the pot
		* @returns returns value from 0 to 1 from formula: (wins + 0.5*ties) / sum of all
		*/
		double getEquity() const;
	};

	/**
	* @brief Function that simulates sampleCount number of games and returns outcomes of these games
	* @details It randomly generates possible community cards and possible opponents' cards and simulates the results, sampleCount times it returns how many times it won, tied or lost
	* @param playersCards currently known player's cards
	* @param currentCommunityCards currently known community cards
	* @param opponentCount how many opponents there are (all players - 1)
	* @param generator reference to existing generator
	* @param sampleCount how many simulations there will be
	* @return struct containing number of simulated wins, ties and losses
	*/
	OutcomeCount getOutcomes(const std::array<Card, 2>& playerCards, const std::vector<Card>& currentCommunityCards, int opponentCount, std::mt19937& generator, int sampleCount = SAMPLE_COUNT);
}