#include <gtest/gtest.h>
#include "player/MonteCarlo.h"
#include "cards/Cards.h"
#include <array>
#include <vector>
#include <random>


TEST(MonteCarlo, OutcomesEqualsSampleCount)
{
	std::mt19937 gen{ 1234 };

	std::array<Card, 2> playerCards{{ 
		{CardSuit::CLUBS, CardRank::ACE},
		{CardSuit::HEARTS, CardRank::ACE}
	}};

	std::vector<Card> testCommunityCards{
		{CardSuit::CLUBS, CardRank::FOUR},
		{CardSuit::HEARTS, CardRank::NINE},
		{CardSuit::DIAMONDS, CardRank::KING}
	};

	MonteCarlo::OutcomeCount outcomes{ MonteCarlo::getOutcomes(playerCards, testCommunityCards, 3, gen, 300) };
	MonteCarlo::OutcomeCount outcomesTwo{ MonteCarlo::getOutcomes(playerCards, testCommunityCards, 3, gen, 500) };

	EXPECT_EQ((outcomes.ties + outcomes.losses + outcomes.wins), 300);
	EXPECT_EQ((outcomesTwo.ties + outcomesTwo.losses + outcomesTwo.wins), 500);
}

TEST(MonteCarlo, ExpectNearKnownValue)
{
	std::mt19937 gen{ 1234 };

	std::array<Card, 2> playerCards{ {
		{CardSuit::CLUBS, CardRank::ACE},
		{CardSuit::HEARTS, CardRank::ACE}
	} };

	std::vector<Card> testCommunityCards{
		{CardSuit::CLUBS, CardRank::FOUR},
		{CardSuit::HEARTS, CardRank::NINE},
		{CardSuit::DIAMONDS, CardRank::KING}
	};

	MonteCarlo::OutcomeCount outcomes{ MonteCarlo::getOutcomes(playerCards, {}, 1, gen, 10000) };

	EXPECT_NEAR(outcomes.getEquity(), 0.85, 0.02);
	EXPECT_NEAR((MonteCarlo::getOutcomes(playerCards, testCommunityCards, 1, gen, 10000).getEquity()), 0.88, 0.02);		// 0.88 counted from online calculator
}

TEST(MonteCarlo, MoreOpponentsLowersEquity)
{
	std::mt19937 gen{ 1234 };

	std::array<Card, 2> playerCards{ {
		{CardSuit::CLUBS, CardRank::ACE},
		{CardSuit::HEARTS, CardRank::ACE}
	} };

	double oneOpponentEquity{ MonteCarlo::getOutcomes(playerCards, {}, 1, gen, 10000).getEquity() };
	double fiveOpponentsEquity{ MonteCarlo::getOutcomes(playerCards, {}, 5, gen, 10000).getEquity() };

	EXPECT_LT(fiveOpponentsEquity, oneOpponentEquity);
}

TEST(MonteCarlo, GuaranteedWin)
{
	std::mt19937 gen{ 1234 };
	std::array<Card, 2> playerCards{ {
		{CardSuit::HEARTS, CardRank::ACE},
		{CardSuit::HEARTS, CardRank::KING}
	} };

	std::vector<Card> testCommunityCards{
		{CardSuit::HEARTS, CardRank::QUEEN},
		{CardSuit::HEARTS, CardRank::JACK},
		{CardSuit::HEARTS, CardRank::TEN},
		{CardSuit::SPADES, CardRank::TWO},
		{CardSuit::CLUBS, CardRank::FOUR}
	};

	MonteCarlo::OutcomeCount outcomes{ MonteCarlo::getOutcomes(playerCards, testCommunityCards, 7, gen, 10000) };
	EXPECT_EQ(outcomes.wins, 10000);

}