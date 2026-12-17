/**
 * @file clientMain.cpp
 * @brief File containing main file for client
 */

#include "ClientNetworkManager.h"
#include "TexasHoldemManager.h"
#include "IOutputHandler.h"
#include "IInputHandler.h"
#include "ConsolePlayerChannel.h"
#include "ConsoleMenuView.h"
#include "ConsoleMenuController.h"
#include "GameSettings.h"
#include "GameApplication.h"
#include <boost/asio.hpp>
#include <nlohmann/json.hpp>
#include <iostream>
#include <string>
#include <optional>
#include <memory>

using asiotcp = boost::asio::ip::tcp;
using json = nlohmann::json;

int main()
{
	/*
	try
	{


		boost::asio::io_context io_context;

		asiotcp::socket socket(io_context);

		socket.connect(asiotcp::tcp::endpoint(boost::asio::ip::make_address("127.0.0.1"), 1234));

		std::string receivedMessage;

		boost::asio::streambuf receiveBuffer;

		std::string message;

		std::cin >> message;

		boost::system::error_code error;

		message += '\n';

		boost::asio::write(socket, boost::asio::buffer(message), error);

		boost::asio::read_until(socket, receiveBuffer, '\n');

		std::istream is(&receiveBuffer);
		std::getline(is, receivedMessage);

		json jReceived = json::parse(receivedMessage);

		Card receivedCard = jReceived.get<Card>();

		std::cout << "RECEIVED: " << CardFormatter::getCardName(receivedCard).wholeCardString() << std::endl;

		int value;

		std::cin >> value;

	}
	catch (std::exception& e)
	{
		std::cout << "ERROR: " << e.what() << std::endl;
	}
	*/

	//boost::asio::io_context ioContext;
	//std::shared_ptr pOutputHandler = std::make_shared<ConsoleOutputHandler>();
	//std::shared_ptr pInputHandler = std::make_shared<ConsoleInputHandler>();

	//ClientNetworkManager gameManager{ ioContext, pOutputHandler, pInputHandler };

	//gameManager.tryToConnectToServer("127.0.0.1", 1234);

	//gameManager.runLoop();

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