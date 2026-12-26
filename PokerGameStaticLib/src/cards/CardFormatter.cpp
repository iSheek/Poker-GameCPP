/**
 * @file CardFormatter.cpp
 * @brief File containing definition of CardFormatter methods
 */
#include "cards/CardFormatter.h"
#include <string>

CardStrings CardFormatter::getCardName(const Card& card)
{
    std::string rankStr;
    switch (card.rank)
    {
    case CardRank::NONE:  rankStr = "NONE"; break;
    case CardRank::ACE:   rankStr = "A"; break;
    case CardRank::KING:  rankStr = "K"; break;
    case CardRank::QUEEN: rankStr = "Q"; break;
    case CardRank::JACK:  rankStr = "J"; break;
    case CardRank::TEN:   rankStr = "10"; break;
    default:              rankStr = std::to_string((int)card.rank); break;
    }

    std::string suitStr;
    switch (card.suit)
    {
    case CardSuit::NONE:     suitStr = "NONE"; break;
    case CardSuit::HEARTS:   suitStr = "Hearts"; break;
    case CardSuit::DIAMONDS: suitStr = "Diamonds"; break;
    case CardSuit::CLUBS:    suitStr = "Clubs"; break;
    case CardSuit::SPADES:   suitStr = "Spades"; break;
    default:                 suitStr = "???"; break;
    }

    return { rankStr, suitStr };
}


std::string CardFormatter::getHandName(PokerHand hand)
{
    switch (hand)
    {
    case PokerHand::ROYAL_FLUSH:     return "ROYAL FLUSH";
    case PokerHand::STRAIGHT_FLUSH:  return "STRAIGHT FLUSH";
    case PokerHand::FOUR_OF_A_KIND:  return "FOUR OF A KIND";
    case PokerHand::FULL_HOUSE:      return "FULL HOUSE";
    case PokerHand::FLUSH:           return "FLUSH";
    case PokerHand::STRAIGHT:        return "STRAIGHT";
    case PokerHand::THREE_OF_A_KIND: return "THREE OF A KIND";
    case PokerHand::TWO_PAIR:        return "TWO PAIR";
    case PokerHand::ONE_PAIR:        return "ONE PAIR";
    case PokerHand::HIGH_CARD:       return "HIGH CARD";
    default:                         return "UNKNOWN HAND";
    }
}