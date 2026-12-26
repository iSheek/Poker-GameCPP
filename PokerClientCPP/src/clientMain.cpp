/**
 * @file clientMain.cpp
 * @brief File containing main file for client
 */


#include "console/ConsolePlayerChannel.h"
#include "ConsoleMenuView.h"
#include "ConsoleMenuController.h"
#include "app/GameSettings.h"
#include "app/GameApplication.h"
#include <iostream>
#include <string>
#include <optional>
#include <memory>

int main()
{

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