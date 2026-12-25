#include <gtest/gtest.h>
#include "cards/Deck.h"
#include "cards/Cards.h"
#include <algorithm>
#include <set>
#include <vector>

TEST(Deck, FullUniqueDeck)
{
	Deck deck{};
	
	std::vector<Card> vectorCards{deck.getDeck()};

	std::set<int> cardsSet;
	
	bool hasNone{ false };
	for (const auto& card : vectorCards )
	{
		int cardInt{(static_cast<int>(card.suit) * 100) + static_cast<int>(card.rank)};
		cardsSet.emplace(cardInt);

		if (card.rank == CardRank::NONE || card.suit == CardSuit::NONE)
		{
			hasNone = true;
		}
	}
	
	EXPECT_EQ(deck.getCardsLeft(), 52);
	EXPECT_EQ(cardsSet.size(), 52);
	EXPECT_FALSE(hasNone);
}

TEST(Deck, ShufflesWorks)
{
	Deck deck{};

	std::vector<Card> vectorCards{ deck.getDeck() };

	deck.shuffleDeck();
	std::vector<Card> newVectorCards{ deck.getDeck() };
	EXPECT_TRUE(std::is_permutation(vectorCards.begin(), vectorCards.end(), newVectorCards.begin(), newVectorCards.end()));
	EXPECT_NE(newVectorCards, vectorCards);
}

TEST(Deck, GettingCardTakesItFromDeck)
{
	Deck deck{};
	deck.shuffleDeck();
	int beforeCount{ deck.getCardsLeft() };
	std::vector<Card> vectorCards{ deck.getDeck() };

	Card card{ deck.drawCard() };
	int afterCount{ deck.getCardsLeft() };
	std::vector<Card> vectorAfterDraw{ deck.getDeck() };

	auto it{ std::find(vectorAfterDraw.begin(), vectorAfterDraw.end(), card) };
	
	EXPECT_EQ(it, vectorAfterDraw.end());
	EXPECT_EQ(beforeCount-1, afterCount);
	EXPECT_EQ(vectorCards.back(), card);
}

TEST(Deck, EmptyDeckDrawsNONE)
{
	Deck deck{};
	std::vector<Card> vectorCards{ deck.getDeck() };

	for (size_t i{}; i < vectorCards.size(); ++i)
	{
		deck.drawCard();
	}

	Card noneCard{ deck.drawCard() };
	int countAfterEmpty{ deck.getCardsLeft() };

	EXPECT_EQ(countAfterEmpty, 0);
	EXPECT_EQ(noneCard, (Card{ CardSuit::NONE, CardRank::NONE }));
}

TEST(Deck, ResetsWorks)
{
	Deck deck{};
	std::vector<Card> vectorCards{ deck.getDeck() };

	for (size_t i{}; i < vectorCards.size(); ++i)
	{
		deck.drawCard();
	}

	int countAfterEmpty{ deck.getCardsLeft() };
	deck.resetDeck();

	EXPECT_EQ(countAfterEmpty, 0);
	EXPECT_EQ(deck.getCardsLeft(), 52);
	EXPECT_NE(deck.drawCard(), (Card{ CardSuit::NONE, CardRank::NONE }));

}