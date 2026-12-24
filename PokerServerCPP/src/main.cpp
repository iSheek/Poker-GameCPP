/**
 * @file main.cpp
 * @brief File containing main file for server
 */
#include <iostream>
#include "Deck.h"
#include <memory>
#include "TexasHoldemManager.h"
#include "ConsolePlayerChannel.h"
#include "HumanPlayerLogic.h"
#include "BotPlayerLogic.h"
#include "ServerManager.h"
#include <thread>
#include <chrono>
#include <boost/asio.hpp>
#include <nlohmann/json.hpp>
#include <random>
#include "MonteCarlo.h"
#include "HandEvaluator.h"
#include "CardFormatter.h"

int main() {
    
    std::mt19937 gen{ 12345 };


    {
        Card firstCard{ .suit = CardSuit::SPADES, .rank = CardRank::ACE };
        Card secondCard{ .suit = CardSuit::CLUBS, .rank = CardRank::ACE };

        auto beforeTime{ std::chrono::steady_clock::now() };
        MonteCarlo::OutcomeCount outcomes{ MonteCarlo::getOutcomes({firstCard, secondCard}, {}, 1, gen, 10000) };
        auto afterTime{ std::chrono::steady_clock::now() };

        std::cout << "STARTING CARDS: " << CardFormatter::getCardName(firstCard).wholeCardString() << ", " << CardFormatter::getCardName(secondCard).wholeCardString() << '\n';
        std::cout << "====================================\n";
        std::cout << "WINS: " << outcomes.wins << '\n';
        std::cout << "TIES: " << outcomes.ties << '\n';
        std::cout << "LOSSES: " << outcomes.losses << '\n';
        std::cout << "====================================\n";
        std::cout << "EQUITY: " << outcomes.getEquity() << '\n';
        std::cout << "====================================\n";
        std::cout << "TIME: " << std::chrono::duration_cast<std::chrono::milliseconds>(afterTime - beforeTime).count() << "MS\n";
    }

    std::cout << "\n\n\n";

    {
        Card firstCard{ .suit = CardSuit::SPADES, .rank = CardRank::SEVEN };
        Card secondCard{ .suit = CardSuit::HEARTS, .rank = CardRank::TWO };

        auto beforeTime{ std::chrono::steady_clock::now() };
        MonteCarlo::OutcomeCount outcomes{ MonteCarlo::getOutcomes({firstCard, secondCard}, {}, 1, gen, 10000) };
        auto afterTime{ std::chrono::steady_clock::now() };

        std::cout << "STARTING CARDS: " << CardFormatter::getCardName(firstCard).wholeCardString() << ", " << CardFormatter::getCardName(secondCard).wholeCardString() << '\n';
        std::cout << "====================================\n";
        std::cout << "WINS: " << outcomes.wins << '\n';
        std::cout << "TIES: " << outcomes.ties << '\n';
        std::cout << "LOSSES: " << outcomes.losses << '\n';
        std::cout << "====================================\n";
        std::cout << "EQUITY: " << outcomes.getEquity() << '\n';
        std::cout << "====================================\n";
        std::cout << "TIME: " << std::chrono::duration_cast<std::chrono::milliseconds>(afterTime - beforeTime).count() << "MS\n";
    }

    return 0;
}