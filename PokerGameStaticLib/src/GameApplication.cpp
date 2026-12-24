/**
 * @file GameApplication.cpp
 * @brief File containing definition for GameApplication's methods
 */


#include "GameApplication.h"
#include "TexasHoldemManager.h"
#include "HumanPlayerLogic.h"
#include "BotPlayerLogic.h"
#include "IOutputHandler.h"
#include "IInputHandler.h"
#include "ClientNetworkManager.h"
#include "ServerManager.h"
#include "PathUtils.h"
#include "LibConstants.h"
#include <boost/asio.hpp>
#include <random>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <chrono>
#include <iostream>
#include <thread>
#include <memory>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <stop_token>

namespace
{
	constexpr auto BOT_NAMES_FILE = "bot_names.txt";

	/**
	* @brief Helper function that get vector of all bots' names that will be used
	* @details It reads from a file (BOT_NAMES_FILE) names, normalizes them, skips empty and duplicates,
	* if there is more bots than names then it repeats the name with next number, if there is no nicknames then it uses "PLAYER", adds BOT before every name
	* @throws std::runtime_error when there is no file
	* @param botCount amount of bots
	* @param dirPath path of directory where .exe is
	* @return vector containing names of the bots
	*/
	std::vector<std::string> getBotsNames(int botCount, const std::filesystem::path& dirPath)
	{
		assert(botCount >= 0);

		std::ifstream botFile{};
		botFile.open(dirPath / BOT_NAMES_FILE);
		if (!botFile)
		{
			throw std::runtime_error("ERROR BOT NAMES FILE NOT OPENED!");
		}

		std::string line{};
		std::unordered_set<std::string> namesSet{};
		while (std::getline(botFile, line))
		{
			for (auto& c : line)
			{	
				int asciiValue{ static_cast<int>(c) };
				if ((asciiValue >= static_cast<int>('A') && asciiValue <= static_cast<int>('Z')) || (asciiValue >= static_cast<int>('a') && asciiValue <= static_cast<int>('z')))
				{
					c = std::toupper(static_cast<unsigned char>(c));
				}
				else c = ' ';
			}

			std::string correctName{};
			for (const auto& c : line)
			{
				if (c != ' ')
				{
					correctName.push_back(c);
				}
			}
			if(correctName.size() > (LibConstants::MAX_NICK_LENGTH - LibConstants::BOT_PREFIX.size())) continue;
			if(!correctName.empty()) namesSet.insert(correctName);
		}

		if (namesSet.empty())
		{
			namesSet.insert("PLAYER");
		}

		std::vector<std::string> toReturn{};
		toReturn.insert(toReturn.end(), namesSet.begin(), namesSet.end());

		if (namesSet.size() < botCount)
		{
			std::vector<std::string> additionalNames{};
			auto it{namesSet.begin()};
			int i{ 2 };
			while (additionalNames.size() + namesSet.size() < botCount)
			{
				additionalNames.push_back((*it++ + std::to_string(i)));
				if (it == namesSet.end())
				{
					it = namesSet.begin();
					i += 1;
				}
			}
			toReturn.insert(toReturn.end(), additionalNames.begin(), additionalNames.end());
		}

		for (auto& name : toReturn )
		{
			name = std::string(LibConstants::BOT_PREFIX) + name;
		}

		std::random_device rd;
		std::mt19937 gen(rd());

		std::shuffle(toReturn.begin(), toReturn.end(), gen);
		toReturn.resize(botCount);
		return toReturn;

	}
}


GameEndStatus GameApplication::startSingleplayer()
{
	TexasHoldemManager manager{ this->pHandler };

	auto mainPlayer = std::make_shared<HumanPlayerLogic>(this->startingChips, this->pHandler);
	mainPlayer->setPlayerName(this->playerName);
	manager.addPlayer(mainPlayer);

	std::filesystem::path realPath{ PathUtils::getMainDirPath() };

	realPath /= "data";
	if (!std::filesystem::is_directory(realPath))
	{
		throw std::runtime_error("ERROR DATA FOLDER NOT FOUND: " + realPath.string());
	}

	auto botNames{ getBotsNames(playerCount - 1, realPath) };

	for (int i = 0; i < (playerCount-1); ++i)
	{
		auto bot = std::make_shared<BotPlayerLogic>(botNames[i], this->startingChips, this->stopToken);
		manager.addPlayer(bot);
	}

	manager.shufflePlayers();
	while (true)
	{
		if (stopToken.stop_requested())
		{
			return GameEndStatus::INTERRUPTED;
		}
		manager.playRound();

		if (mainPlayer->getChips() == 0)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(1000));
			return GameEndStatus::LOSE;
		}
		else if (manager.getCurrentPlayerCount() <= 1)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(1000));

			return GameEndStatus::WIN;
		}

	}


}

GameEndStatus GameApplication::startMultiplayer()
{

	if (this->isHost)
	{
		try {
			serverManager.emplace(playerCount, port);
		}
		catch (const std::exception &e)
		{
			std::cerr << e.what() << '\n';
			return GameEndStatus::FAILED_TO_HOST;
		}
		
		serverThread = std::jthread([this](std::stop_token serverStopToken) {
			
			try
			{
				if (!serverManager.has_value()) return;

				std::stop_callback stopCallback{ serverStopToken, [this]() {
					serverManager.value().stop();
				} };

				if (serverManager.value().acceptPlayers())
				{
					serverManager.value().startGame(startingChips, serverStopToken);
				}
			}
			catch (const std::exception& e)
			{
				std::cerr << e.what() << '\n';
			}
			
		});
	
	
	}


	boost::asio::io_context ioContext;

	ClientNetworkManager networkManager{ ioContext, pHandler };

	std::stop_callback stopCallback{ stopToken, [&ioContext]() {
			ioContext.stop();
		} 
	};
	

	auto connectionResult{ networkManager.tryToConnectToServer(this->ipAddress, this->port, this->playerName) };

	switch (connectionResult)
	{
	case ConnectionResult::SUCCESS:
		break;
	case ConnectionResult::COULD_NOT_CONNECT:
		return GameEndStatus::FAILED_TO_CONNECT;
		break;
	case ConnectionResult::INVALID_NICKNAME:
		return GameEndStatus::INVALID_NICKNAME;
		break;
	case ConnectionResult::NICKNAME_TAKEN:
		return GameEndStatus::NICKNAME_TAKEN;
		break;
	}


	networkManager.runLoop();


	if (stopToken.stop_requested())
	{
		return GameEndStatus::INTERRUPTED;
	}
	if (networkManager.getGameEndStatus().has_value())
	{
		return networkManager.getGameEndStatus().value();
	}
	return GameEndStatus::CONNECTION_LOST;
}
