/**
* @file MonteCarlo.cpp
* @brief File containing definition of MonteCarlo namespace's functions
*/

#include "player/MonteCarlo.h"

#include "cards/Deck.h"
#include "cards/Cards.h"
#include "hand/HandScore.h"
#include "hand/HandEvaluator.h"

#include <algorithm>
#include <array>
#include <cassert>
#include <vector>
#include <random>


using namespace MonteCarlo;

OutcomeCount MonteCarlo::getOutcomes(const std::array<Card, 2>& playerCards, const std::vector<Card>& currentCommunityCards, int opponentCount, std::mt19937& generator, int sampleCount)
{
	assert(currentCommunityCards.size() == 0 || currentCommunityCards.size() == 3 || currentCommunityCards.size() == 4 || currentCommunityCards.size() == 5);
	assert(opponentCount > 0);


	OutcomeCount outcomes{};

	Deck simulatedDeck{};
	std::vector<Card> simulationVector{ simulatedDeck.getDeck() };

	for (const auto& playerCard : playerCards)
	{
		auto it{ std::find(simulationVector.begin(), simulationVector.end(), playerCard) };
		assert(it != simulationVector.end());
		if (it != simulationVector.end())
		{
			simulationVector.erase(it);
		}
	}

	for (const auto& communityCard : currentCommunityCards)
	{
		auto it{ std::find(simulationVector.begin(), simulationVector.end(), communityCard) };
		assert(it != simulationVector.end());
		if (it != simulationVector.end())
		{
			simulationVector.erase(it);
		}
	}

	while (sampleCount > 0)
	{
		std::shuffle(simulationVector.begin(), simulationVector.end(), generator);
		int i{ 0 };	// used for getting next cards;

		std::vector<Card> simulatedCommunityCards{ currentCommunityCards };

		while (simulatedCommunityCards.size() < 5)
		{
			simulatedCommunityCards.push_back(simulationVector[i++]);
		}

		std::vector<std::vector<Card>> opponentsCards{};

		while (static_cast<int>(opponentsCards.size()) < opponentCount)
		{
			std::vector<Card> cards{};
			while (cards.size() < 2)
			{
				cards.push_back(simulationVector[i++]);
			}
			opponentsCards.push_back(cards);
		}

		std::vector<HandScore> handScores{};

		std::vector<Card> ourPossibleCards{ simulatedCommunityCards.begin(), simulatedCommunityCards.end() };
		ourPossibleCards.insert(ourPossibleCards.end(), playerCards.begin(), playerCards.end());

		handScores.push_back(HandEvaluator::Evaluate(ourPossibleCards));

		for (auto& opponentCards : opponentsCards)
		{
			opponentCards.insert(opponentCards.end(), simulatedCommunityCards.begin(), simulatedCommunityCards.end());
			handScores.push_back(HandEvaluator::Evaluate(opponentCards));
		}

		bool hasLost{ false };
		int tiedCount{ 0 };
		// 1 because index 0 is our player
		for (size_t n{ 1 }; n < handScores.size(); ++n)
		{
			if (handScores[n] > handScores[0])
			{
				hasLost = true;
				break;
			}
			if (handScores[n] == handScores[0])
			{
				tiedCount++;
			}
		}

		if (hasLost)
		{
			outcomes.losses++;
		}
		else if (tiedCount > 0)
		{
			outcomes.ties++;
		}
		else
		{
			outcomes.wins++;
		}
		--sampleCount;
	}

	return outcomes;

}

double MonteCarlo::OutcomeCount::getEquity() const
{
	double winSum{static_cast<double>(wins + (0.5*ties))};
	double sum{ static_cast<double>(wins + ties + losses) };
	assert(sum > 0.0);
	return winSum / sum;
}
