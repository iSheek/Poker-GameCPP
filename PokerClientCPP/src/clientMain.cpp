/**
 * @file clientMain.cpp
 * @brief File containing main file for client
 */


#include "console/ConsolePlayerChannel.h"
#include "ConsoleMenuView.h"
#include "ConsoleMenuController.h"
#include "app/GameSettings.h"
#include "app/GameApplication.h"
#include "player/MonteCarlo.h"
#include "cards/Cards.h"
#include <iostream>
#include <string>
#include <optional>
#include <memory>
#include <chrono>
#include <random>
#include <array>
#include <algorithm>
#include <numeric>

int main(int argc, char* argv[])
{
	if ( argc != 7 && argv[1] != nullptr && std::string(argv[1]) == "-t" && argv[2] != nullptr && argv[3] != nullptr && std::string(argv[3]) == "-o" && argv[4] != nullptr)
	{
		int count{ std::stoi(argv[2])};
		int opponentCount{ std::stoi(argv[4]) };
		std::random_device rd{};
		std::mt19937 gen{rd()};
		std::array<Card, 2> playerCards{ {
			Card{.suit = CardSuit::DIAMONDS, .rank = CardRank::TWO}, Card{.suit = CardSuit::HEARTS, .rank = CardRank::ACE}
			}};
		
		auto begin{std::chrono::steady_clock::now()};
		[[maybe_unused]] auto outcome = MonteCarlo::getOutcomes(playerCards, {}, opponentCount, gen, count);
		auto end{ std::chrono::steady_clock::now()};

		std::cout << "====================\n";
		std::cout << "SAMPLECOUNT: " << count << '\n';
		std::cout << "OPPONENTCOUNT: " << opponentCount << '\n';
		std::cout << "====================\n";
		std::cout << "TIME: " << std::chrono::duration_cast<std::chrono::milliseconds>(end - begin) << "\n";
		return 0;
	}
	else if (argc == 7  && std::string(argv[1]) == "-t" && std::string(argv[3]) == "-o" && std::string(argv[5]) == "-c")
	{
		int count{ std::stoi(argv[2]) };
		int opponentCount{ std::stoi(argv[4]) };
		int numberOfTries{ std::stoi(argv[6]) };
		std::mt19937 gen{ 999 };
		std::array<Card, 2> playerCards{ {
			Card{.suit = CardSuit::DIAMONDS, .rank = CardRank::TWO}, Card{.suit = CardSuit::HEARTS, .rank = CardRank::ACE}
			} };

		double equity{};
		for (size_t i = 0; i < 5; i++)
		{
			auto outcome = MonteCarlo::getOutcomes(playerCards, {}, opponentCount, gen, count);
			equity += outcome.getEquity();
		}

		std::vector<double> times{};


		for (size_t i = 0; i < numberOfTries; i++)
		{
			auto begin{ std::chrono::steady_clock::now() };
			auto outcome = MonteCarlo::getOutcomes(playerCards, {}, opponentCount, gen, count);
			auto end{ std::chrono::steady_clock::now() };
			equity += outcome.getEquity();
			times.emplace_back((std::chrono::duration<double, std::milli>(end - begin).count()));
		}

		auto minmax{ std::minmax_element(times.begin(), times.end()) };

		std::cout << "====================\n";
		std::cout << "SAMPLECOUNT: " << count << '\n';
		std::cout << "OPPONENTCOUNT: " << opponentCount << '\n';
		std::cout << "====================\n";
		std::cout << "TRIES: " << numberOfTries << '\n';
		std::cout << "====================\n";
		std::cout << "AVG TIME(ms): " << (std::accumulate(times.begin(), times.end(), 0.0)/numberOfTries)<< '\n';
		std::cout << "MIN(ms): " << *minmax.first << '\n';
		std::cout << "MAX(ms): " << *minmax.second << '\n';
		std::cout << "\n\n\n" << "equity: " << equity << '\n';
		return 0;
	}


	ConsoleMenuView menuView;
	ConsoleMenuController menuController(menuView);

	GameSettings settings{};
	
	while (true)
	{
		settings = menuController.runAndGetSettings();
		if (settings == GameSettings{ .port = -1 })
		{
			return 0;
		}
		else if (settings == GameSettings{})
		{
			continue;
		}
		else break;
	}

	std::shared_ptr<ConsolePlayerChannel> consolePlayer{ std::make_shared<ConsolePlayerChannel>() };

	GameApplication gameApp(settings, consolePlayer);

	std::optional<GameEndStatus> result{};

	if (settings.isMultiplayer)
	{
		result = gameApp.startMultiplayer();
	}
	else
	{
		result = gameApp.startSingleplayer();
	}

	if (result.has_value())
	{
		switch (result.value())
		{
		case GameEndStatus::WIN:
			std::cout << "YOU WON!\n";
			break;
		case GameEndStatus::LOSE:
			std::cout << "YOU LOST!\n";
			break;
		case GameEndStatus::INTERRUPTED:
			std::cout << "GAME INTERRUPTED!\n";
			break;
		case GameEndStatus::CONNECTION_LOST:
			std::cout << "CONNECTION LOST!\n";
			break;
		case GameEndStatus::FAILED_TO_CONNECT:
			std::cout << "FAILED TO CONNECT!\n";
			break;
		case GameEndStatus::FAILED_TO_HOST:
			std::cout << "FAILED TO HOST!\n";
			break;
		case GameEndStatus::NICKNAME_TAKEN:
			std::cout << "NICKNAME IS TAKEN!\n";
			break;
		case GameEndStatus::INVALID_NICKNAME:
			std::cout << "INVALID NICKNAME!\n";
			break;
		}
	}

	return 0;
}