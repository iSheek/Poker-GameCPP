
#include <gtest/gtest.h>
#include "hand/HandEvaluator.h"
#include "cards/Cards.h"
#include <vector>

TEST(HandEvaluator, Successfully_Evaluate_High_Card)
{
    std::vector<Card> highCard{
    Card{ CardSuit::SPADES,   CardRank::ACE   }, Card{ CardSuit::DIAMONDS, CardRank::KING  },
    Card{ CardSuit::CLUBS,    CardRank::NINE  }, Card{ CardSuit::HEARTS,   CardRank::SEVEN },
    Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::DIAMONDS, CardRank::THREE },
    Card{ CardSuit::CLUBS,    CardRank::TWO   } };

    EXPECT_EQ(HandEvaluator::Evaluate(highCard).hand, PokerHand::HIGH_CARD);
}

TEST(HandEvaluator, Successfully_Evaluate_One_Pair)
{
    std::vector<Card> onePair{
    Card{ CardSuit::SPADES,   CardRank::KING  }, Card{ CardSuit::HEARTS,   CardRank::KING  },
    Card{ CardSuit::DIAMONDS, CardRank::NINE  }, Card{ CardSuit::CLUBS,    CardRank::SEVEN },
    Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::THREE },
    Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    EXPECT_EQ(HandEvaluator::Evaluate(onePair).hand, PokerHand::ONE_PAIR);
}

TEST(HandEvaluator, SuccessfullyEvaluateTwoPair)
{
    std::vector<Card> twoPair{
    Card{ CardSuit::SPADES,   CardRank::KING  }, Card{ CardSuit::HEARTS,   CardRank::KING  },
    Card{ CardSuit::DIAMONDS, CardRank::NINE  }, Card{ CardSuit::CLUBS,    CardRank::NINE  },
    Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::THREE },
    Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    EXPECT_EQ(HandEvaluator::Evaluate(twoPair).hand, PokerHand::TWO_PAIR);
}

TEST(HandEvaluator, SuccessfullyEvaluateThreeOfAKind)
{
    std::vector<Card> threeOfAKind{
    Card{ CardSuit::SPADES,   CardRank::QUEEN }, Card{ CardSuit::HEARTS,   CardRank::QUEEN },
    Card{ CardSuit::DIAMONDS, CardRank::QUEEN }, Card{ CardSuit::CLUBS,    CardRank::NINE  },
    Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::THREE },
    Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    EXPECT_EQ(HandEvaluator::Evaluate(threeOfAKind).hand, PokerHand::THREE_OF_A_KIND);
}

TEST(HandEvaluator, SuccessfullyEvaluateStraight)
{
    std::vector<Card> straight{
    Card{ CardSuit::SPADES,   CardRank::NINE  }, Card{ CardSuit::HEARTS,   CardRank::EIGHT },
    Card{ CardSuit::DIAMONDS, CardRank::SEVEN }, Card{ CardSuit::CLUBS,    CardRank::SIX   },
    Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::KING  },
    Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    EXPECT_EQ(HandEvaluator::Evaluate(straight).hand, PokerHand::STRAIGHT);
}

TEST(HandEvaluator, SuccessfullyEvaluateFlush)
{
    std::vector<Card> flush{
    Card{ CardSuit::HEARTS,   CardRank::ACE   }, Card{ CardSuit::HEARTS,   CardRank::JACK  },
    Card{ CardSuit::HEARTS,   CardRank::EIGHT }, Card{ CardSuit::HEARTS,   CardRank::SIX   },
    Card{ CardSuit::HEARTS,   CardRank::TWO   }, Card{ CardSuit::SPADES,   CardRank::KING  },
    Card{ CardSuit::DIAMONDS, CardRank::THREE } };

    EXPECT_EQ(HandEvaluator::Evaluate(flush).hand, PokerHand::FLUSH);
}

TEST(HandEvaluator, SuccessfullyEvaluateFullHouse)
{
    std::vector<Card> fullHouse{
    Card{ CardSuit::SPADES,   CardRank::JACK  }, Card{ CardSuit::HEARTS,   CardRank::JACK  },
    Card{ CardSuit::DIAMONDS, CardRank::JACK  }, Card{ CardSuit::CLUBS,    CardRank::FOUR  },
    Card{ CardSuit::SPADES,   CardRank::FOUR  }, Card{ CardSuit::HEARTS,   CardRank::NINE  },
    Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    EXPECT_EQ(HandEvaluator::Evaluate(fullHouse).hand, PokerHand::FULL_HOUSE);
}

TEST(HandEvaluator, SuccessfullyEvaluateFourOfAKind)
{
    std::vector<Card> fourOfAKind{
    Card{ CardSuit::SPADES,   CardRank::SEVEN }, Card{ CardSuit::HEARTS,   CardRank::SEVEN },
    Card{ CardSuit::DIAMONDS, CardRank::SEVEN }, Card{ CardSuit::CLUBS,    CardRank::SEVEN },
    Card{ CardSuit::SPADES,   CardRank::KING  }, Card{ CardSuit::HEARTS,   CardRank::NINE  },
    Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    EXPECT_EQ(HandEvaluator::Evaluate(fourOfAKind).hand, PokerHand::FOUR_OF_A_KIND);
}

TEST(HandEvaluator, SuccessfullyEvaluateStraightFlush)
{
    std::vector<Card> straightFlush{
    Card{ CardSuit::CLUBS,    CardRank::NINE  }, Card{ CardSuit::CLUBS,    CardRank::EIGHT },
    Card{ CardSuit::CLUBS,    CardRank::SEVEN }, Card{ CardSuit::CLUBS,    CardRank::SIX   },
    Card{ CardSuit::CLUBS,    CardRank::FIVE  }, Card{ CardSuit::DIAMONDS, CardRank::ACE   },
    Card{ CardSuit::HEARTS,   CardRank::KING  } };

    EXPECT_EQ(HandEvaluator::Evaluate(straightFlush).hand, PokerHand::STRAIGHT_FLUSH);
}

TEST(HandEvaluator, SuccessfullyEvaluateRoyalFlush)
{
    std::vector<Card> royalFlush{
    Card{ CardSuit::DIAMONDS, CardRank::ACE   }, Card{ CardSuit::DIAMONDS, CardRank::KING  },
    Card{ CardSuit::DIAMONDS, CardRank::QUEEN }, Card{ CardSuit::DIAMONDS, CardRank::JACK  },
    Card{ CardSuit::DIAMONDS, CardRank::TEN   }, Card{ CardSuit::SPADES,   CardRank::THREE },
    Card{ CardSuit::HEARTS,   CardRank::TWO   } };

    EXPECT_EQ(HandEvaluator::Evaluate(royalFlush).hand, PokerHand::ROYAL_FLUSH);
}


TEST(HandEvaluator, EdgeCaseSuccessfullyEvaluateStraight)
{
    // A-2-3-4-5 -- ace should be treated as one, should be straight
    std::vector<Card> wheelStraight{
    Card{ CardSuit::SPADES,   CardRank::ACE   }, Card{ CardSuit::HEARTS,   CardRank::TWO   },
    Card{ CardSuit::DIAMONDS, CardRank::THREE }, Card{ CardSuit::CLUBS,    CardRank::FOUR  },
    Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::NINE  },
    Card{ CardSuit::DIAMONDS, CardRank::KING  } };

    EXPECT_EQ(HandEvaluator::Evaluate(wheelStraight).hand, PokerHand::STRAIGHT);
}

TEST(HandEvaluator, EdgeCaseSuccessfullyEvaluateStraightFlush)
{
    // A-2-3-4-5 -- ace should be treated as one, should be straight flush and not royal flush
    std::vector<Card> wheelStraightFlush{
        Card{ CardSuit::HEARTS,   CardRank::ACE   }, Card{ CardSuit::HEARTS,   CardRank::TWO   },
        Card{ CardSuit::HEARTS,   CardRank::THREE }, Card{ CardSuit::HEARTS,   CardRank::FOUR  },
        Card{ CardSuit::HEARTS,   CardRank::FIVE  }, Card{ CardSuit::SPADES,   CardRank::NINE  },
        Card{ CardSuit::DIAMONDS, CardRank::KING  } };

    EXPECT_EQ(HandEvaluator::Evaluate(wheelStraightFlush).hand, PokerHand::STRAIGHT_FLUSH);
}

TEST(HandEvaluator, KickersSuccessfullyWins)
{
    std::vector<Card> pairKingsAceKicker{
    Card{ CardSuit::SPADES,   CardRank::KING  }, Card{ CardSuit::HEARTS,   CardRank::KING  },
    Card{ CardSuit::DIAMONDS, CardRank::ACE   }, Card{ CardSuit::CLUBS,    CardRank::NINE  },
    Card{ CardSuit::SPADES,   CardRank::SEVEN }, Card{ CardSuit::HEARTS,   CardRank::FOUR  },
    Card{ CardSuit::DIAMONDS, CardRank::TWO   } };
    
    std::vector<Card> pairKingsQueenKicker{
        Card{ CardSuit::CLUBS,    CardRank::KING  }, Card{ CardSuit::DIAMONDS, CardRank::KING  },
        Card{ CardSuit::SPADES,   CardRank::QUEEN }, Card{ CardSuit::HEARTS,   CardRank::NINE  },
        Card{ CardSuit::CLUBS,    CardRank::SEVEN }, Card{ CardSuit::DIAMONDS, CardRank::FOUR  },
        Card{ CardSuit::SPADES,   CardRank::TWO   } };

    EXPECT_TRUE(HandEvaluator::Evaluate(pairKingsAceKicker) > HandEvaluator::Evaluate(pairKingsQueenKicker));
}

TEST(HandEvaluator, HandsShouldBeEqual)
{
    std::vector<Card> boardPlaysFirst{
        Card{ CardSuit::SPADES,   CardRank::ACE   }, Card{ CardSuit::DIAMONDS, CardRank::KING  },
        Card{ CardSuit::CLUBS,    CardRank::QUEEN }, Card{ CardSuit::HEARTS,   CardRank::JACK  },
        Card{ CardSuit::SPADES,   CardRank::TEN   }, Card{ CardSuit::CLUBS,    CardRank::TWO   },
        Card{ CardSuit::DIAMONDS, CardRank::THREE } };

    std::vector<Card> boardPlaysSecond{
        Card{ CardSuit::SPADES,   CardRank::ACE   }, Card{ CardSuit::DIAMONDS, CardRank::KING  },
        Card{ CardSuit::CLUBS,    CardRank::QUEEN }, Card{ CardSuit::HEARTS,   CardRank::JACK  },
        Card{ CardSuit::SPADES,   CardRank::TEN   }, Card{ CardSuit::HEARTS,   CardRank::TWO   },
        Card{ CardSuit::SPADES,   CardRank::FOUR  } };

    EXPECT_TRUE(HandEvaluator::Evaluate(boardPlaysFirst) == HandEvaluator::Evaluate(boardPlaysSecond));
}

TEST(HandEvaluator, HandsShouldBeEqualDiffTwoCards)
{
    std::vector<Card> sixthCardIgnoredFirst{
        Card{ CardSuit::SPADES,   CardRank::ACE   }, Card{ CardSuit::HEARTS,   CardRank::ACE   },
        Card{ CardSuit::DIAMONDS, CardRank::KING  }, Card{ CardSuit::CLUBS,    CardRank::QUEEN },
        Card{ CardSuit::SPADES,   CardRank::JACK  }, Card{ CardSuit::DIAMONDS, CardRank::THREE },
        Card{ CardSuit::CLUBS,    CardRank::TWO   } };
    std::vector<Card> sixthCardIgnoredSecond{
        Card{ CardSuit::SPADES,   CardRank::ACE   }, Card{ CardSuit::HEARTS,   CardRank::ACE   },
        Card{ CardSuit::DIAMONDS, CardRank::KING  }, Card{ CardSuit::CLUBS,    CardRank::QUEEN },
        Card{ CardSuit::SPADES,   CardRank::JACK  }, Card{ CardSuit::HEARTS,   CardRank::FOUR  },
        Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    EXPECT_TRUE(HandEvaluator::Evaluate(sixthCardIgnoredFirst) == HandEvaluator::Evaluate(sixthCardIgnoredSecond));
}

TEST(HandEvaluator, EdgeCaseShouldBeFullHouse)
{
    std::vector<Card> fullHouseFromTwoTrips{
        Card{ CardSuit::SPADES,   CardRank::EIGHT }, Card{ CardSuit::HEARTS,   CardRank::EIGHT },
        Card{ CardSuit::DIAMONDS, CardRank::EIGHT }, Card{ CardSuit::CLUBS,    CardRank::THREE },
        Card{ CardSuit::SPADES,   CardRank::THREE }, Card{ CardSuit::HEARTS,   CardRank::THREE },
        Card{ CardSuit::DIAMONDS, CardRank::KING  } };

    auto evaluated{ HandEvaluator::Evaluate(fullHouseFromTwoTrips) };

    EXPECT_EQ(evaluated.hand, PokerHand::FULL_HOUSE);
    ASSERT_GT(evaluated.usedCardsInHand.size(), 0);
    EXPECT_EQ(evaluated.usedCardsInHand[0].rank, CardRank::EIGHT);
}

TEST(HandEvaluator, NONECardShouldThrow)
{
    std::vector<Card> withNoneCard{
    Card{ CardSuit::SPADES,   CardRank::ACE   }, Card{ CardSuit::HEARTS,   CardRank::KING  },
    Card{},                                       Card{ CardSuit::CLUBS,    CardRank::NINE  },
    Card{ CardSuit::SPADES,   CardRank::FIVE  } };
    
    EXPECT_THROW(HandEvaluator::Evaluate(withNoneCard), std::runtime_error);
}

TEST(HandEvaluator, HandScoreIsCorrect)
{
    std::vector<Card> highCard{
        Card{ CardSuit::SPADES,   CardRank::ACE   }, Card{ CardSuit::DIAMONDS, CardRank::KING  },
        Card{ CardSuit::CLUBS,    CardRank::NINE  }, Card{ CardSuit::HEARTS,   CardRank::SEVEN },
        Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::DIAMONDS, CardRank::THREE },
        Card{ CardSuit::CLUBS,    CardRank::TWO   } };

    std::vector<Card> onePair{
        Card{ CardSuit::SPADES,   CardRank::KING  }, Card{ CardSuit::HEARTS,   CardRank::KING  },
        Card{ CardSuit::DIAMONDS, CardRank::NINE  }, Card{ CardSuit::CLUBS,    CardRank::SEVEN },
        Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::THREE },
        Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    std::vector<Card> twoPair{
        Card{ CardSuit::SPADES,   CardRank::KING  }, Card{ CardSuit::HEARTS,   CardRank::KING  },
        Card{ CardSuit::DIAMONDS, CardRank::NINE  }, Card{ CardSuit::CLUBS,    CardRank::NINE  },
        Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::THREE },
        Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    std::vector<Card> threeOfAKind{
        Card{ CardSuit::SPADES,   CardRank::QUEEN }, Card{ CardSuit::HEARTS,   CardRank::QUEEN },
        Card{ CardSuit::DIAMONDS, CardRank::QUEEN }, Card{ CardSuit::CLUBS,    CardRank::NINE  },
        Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::THREE },
        Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    std::vector<Card> straight{
        Card{ CardSuit::SPADES,   CardRank::NINE  }, Card{ CardSuit::HEARTS,   CardRank::EIGHT },
        Card{ CardSuit::DIAMONDS, CardRank::SEVEN }, Card{ CardSuit::CLUBS,    CardRank::SIX   },
        Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::KING  },
        Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    std::vector<Card> flush{
        Card{ CardSuit::HEARTS,   CardRank::ACE   }, Card{ CardSuit::HEARTS,   CardRank::JACK  },
        Card{ CardSuit::HEARTS,   CardRank::EIGHT }, Card{ CardSuit::HEARTS,   CardRank::SIX   },
        Card{ CardSuit::HEARTS,   CardRank::TWO   }, Card{ CardSuit::SPADES,   CardRank::KING  },
        Card{ CardSuit::DIAMONDS, CardRank::THREE } };

    std::vector<Card> fullHouse{
        Card{ CardSuit::SPADES,   CardRank::JACK  }, Card{ CardSuit::HEARTS,   CardRank::JACK  },
        Card{ CardSuit::DIAMONDS, CardRank::JACK  }, Card{ CardSuit::CLUBS,    CardRank::FOUR  },
        Card{ CardSuit::SPADES,   CardRank::FOUR  }, Card{ CardSuit::HEARTS,   CardRank::NINE  },
        Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    std::vector<Card> fourOfAKind{
        Card{ CardSuit::SPADES,   CardRank::SEVEN }, Card{ CardSuit::HEARTS,   CardRank::SEVEN },
        Card{ CardSuit::DIAMONDS, CardRank::SEVEN }, Card{ CardSuit::CLUBS,    CardRank::SEVEN },
        Card{ CardSuit::SPADES,   CardRank::KING  }, Card{ CardSuit::HEARTS,   CardRank::NINE  },
        Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    std::vector<Card> straightFlush{
        Card{ CardSuit::CLUBS,    CardRank::NINE  }, Card{ CardSuit::CLUBS,    CardRank::EIGHT },
        Card{ CardSuit::CLUBS,    CardRank::SEVEN }, Card{ CardSuit::CLUBS,    CardRank::SIX   },
        Card{ CardSuit::CLUBS,    CardRank::FIVE  }, Card{ CardSuit::DIAMONDS, CardRank::ACE   },
        Card{ CardSuit::HEARTS,   CardRank::KING  } };

    std::vector<Card> royalFlush{
        Card{ CardSuit::DIAMONDS, CardRank::ACE   }, Card{ CardSuit::DIAMONDS, CardRank::KING  },
        Card{ CardSuit::DIAMONDS, CardRank::QUEEN }, Card{ CardSuit::DIAMONDS, CardRank::JACK  },
        Card{ CardSuit::DIAMONDS, CardRank::TEN   }, Card{ CardSuit::SPADES,   CardRank::THREE },
        Card{ CardSuit::HEARTS,   CardRank::TWO   } };

    std::vector<std::vector<Card>> allHands{ highCard, onePair, twoPair, threeOfAKind, straight, flush, fullHouse, fourOfAKind, straightFlush, royalFlush };

    std::vector<HandScore> allScores{};

    for (const auto& cards : allHands )
    {
        allScores.push_back(HandEvaluator::Evaluate(cards));
    }

    for (size_t i{1}; i < allScores.size(); ++i)
    {
        EXPECT_TRUE(allScores[i] > allScores[i-1]) << i;
    }

}

TEST(HandEvaluator, ThrowWhenNoCards)
{
    std::vector<Card> noCards{};

    EXPECT_THROW(HandEvaluator::Evaluate(noCards), std::invalid_argument);
}

TEST(HandEvaluator, EvaluatedOnePairIsNotTwoPair)
{
    std::vector<Card> onePair{
    Card{ CardSuit::SPADES,   CardRank::KING  }, Card{ CardSuit::HEARTS,   CardRank::KING  },
    Card{ CardSuit::DIAMONDS, CardRank::NINE  }, Card{ CardSuit::CLUBS,    CardRank::SEVEN },
    Card{ CardSuit::SPADES,   CardRank::FIVE  }, Card{ CardSuit::HEARTS,   CardRank::THREE },
    Card{ CardSuit::DIAMONDS, CardRank::TWO   } };

    EXPECT_FALSE(HandEvaluator::Evaluate(onePair).hand == PokerHand::TWO_PAIR);
}