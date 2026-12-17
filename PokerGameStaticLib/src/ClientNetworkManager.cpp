/**
 * @file ClientNetworkManager.cpp
 * @brief File containing definition for ClientNetworkManager's methods
 */

#include "ClientNetworkManager.h"
#include "IInputHandler.h"
#include "IOutputHandler.h"
#include "NetworkCommands.h"
#include "HandScore.h"
#include "PlayerAction.h"
#include "PlayerState.h"
#include "TableState.h"
#include "PublicPlayerInfo.h"
#include "GameEndStatus.h"
#include "ShowdownResult.h"
#include <boost/asio.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

void ClientNetworkManager::startRead()
{
	boost::asio::async_read_until(socket, receiveBuffer, '\n',
		[this](const boost::system::error_code& error, std::size_t )
		{
			if (error) return;

			std::istream is(&receiveBuffer);
			std::string message;

			std::getline(is, message);
			try
			{
				nlohmann::json jReceived = nlohmann::json::parse(message);

				NetworkCommand methodName = jReceived["method"].get<NetworkCommand>();

				switch (methodName)
				{
				case NetworkCommand::RENDER_TABLE:
					handleRenderTable(jReceived);
					break;
				case NetworkCommand::ON_PLAYER_ACTION:
					handleOnPlayerAction(jReceived);
					break;
				case NetworkCommand::ON_COMMUNITY_CARD_DEALT:
					handleOnCommunityCardDealt(jReceived);
					break;
				case NetworkCommand::REQUEST_ACTION:
					handleRequestAction(jReceived);
					break;
				case NetworkCommand::ON_SHOWDOWN:
					handleOnShowdown(jReceived);
					break;
				case NetworkCommand::GAME_ENDED:
					handleOnGameEnd(jReceived);
					break;
				case NetworkCommand::UNKNOWN:
				default:
					break;
				}
			}
			catch (const std::exception& e)
			{
				std::cout << "ERROR: " << e.what() << "\n";
			}
			if (!gameEndStatus.has_value())
			{
				startRead();
			}
		});
}

void ClientNetworkManager::handleRenderTable(const nlohmann::json& jReceived)
{
	try
	{
		std::vector<PublicPlayerInfo> playersInfo = jReceived["data"]["publicPlayersInfo"].get<std::vector<PublicPlayerInfo>>();
		TableState state = jReceived["data"]["tableState"].get<TableState>();

		this->pPlayerChannel->renderTable(state, playersInfo);
	}
	catch (const std::exception& e)
	{
		std::cout << "ERROR: " << e.what() << '\n';
	}
}

void ClientNetworkManager::handleOnPlayerAction(const nlohmann::json& jReceived)
{
	try
	{
		std::string playerName = jReceived["data"]["playerName"];
		PlayerAction playerAction = jReceived["data"]["playerAction"].get<PlayerAction>();

		this->pPlayerChannel->onPlayerAction(playerName, playerAction);
	}
	catch (const std::exception& e)
	{
		std::cout << "ERROR: " << e.what() << '\n';
	}
}

void ClientNetworkManager::handleOnCommunityCardDealt(const nlohmann::json& jReceived)
{
	try
	{
		Card card = jReceived["data"]["card"].get<Card>();
		this->pPlayerChannel->onCommunityCardDealt(card);
	}
	catch (const std::exception& e)
	{
		std::cout << "ERROR: " << e.what() << '\n';
	}

}

void ClientNetworkManager::handleRequestAction(const nlohmann::json& jReceived)
{
	try
	{
		TableState state = jReceived["data"]["tableState"].get<TableState>();
		PlayerState playerState = jReceived["data"]["playerState"].get<PlayerState>();

		PlayerAction actionToSend = this->pPlayerChannel->requestAction(state, playerState);


		nlohmann::json jRespond = actionToSend;

		std::string message = jRespond.dump() + '\n';

		boost::asio::write(this->socket, boost::asio::buffer(message));
	}
	catch (const std::exception& e)
	{
		std::cout << "ERROR: " << e.what() << "\n";
	}
}

void ClientNetworkManager::handleOnShowdown(const nlohmann::json& jReceived)
{
	try
	{
		ShowdownResult showdownResult = jReceived["data"]["showdownResult"].get<ShowdownResult>();

		this->pPlayerChannel->onShowdown(showdownResult);
	}
	catch (const std::exception& e)
	{
		std::cout << "ERROR: " << e.what() << "\n";
	}
}

void ClientNetworkManager::handleOnGameEnd(const nlohmann::json& jReceived)
{
	try
	{
		bool didWin = jReceived["data"]["didWin"].get<bool>();

		if (didWin)
		{
			gameEndStatus.emplace(GameEndStatus::WIN);
		}
		else
		{
			gameEndStatus.emplace(GameEndStatus::LOSE);
		}
	}
	catch (const std::exception& e)
	{
		std::cout << "ERROR: " << e.what() << "\n";
	}
}


void ClientNetworkManager::runLoop()
{
	startRead();
	ioContext.run();
}

ConnectionResult ClientNetworkManager::tryToConnectToServer(std::string_view ipAddress, int port, std::string_view nickname)
{
	boost::system::error_code error;
	boost::asio::ip::tcp::resolver resolver{socket.get_executor()};
	auto resolved = resolver.resolve(boost::asio::ip::tcp::v4(), ipAddress, std::to_string(port), error);

	if (error)
	{
		std::cerr << error.message() << '\n';
		return ConnectionResult::COULD_NOT_CONNECT;
	}

	boost::asio::connect(this->socket, resolved, error);

	if (error)
	{
		std::cerr << error.message() << '\n';
		return ConnectionResult::COULD_NOT_CONNECT;
	}

	
	PublicPlayerInfo playerInfo;
	playerInfo.name = nickname;
	try
	{
		nlohmann::json jSend;

		jSend = playerInfo;
		std::string message = jSend.dump() + '\n';

		boost::asio::write(this->socket, boost::asio::buffer(message), error);
		if (error)
		{
			std::cerr << error.message() << '\n';
			return ConnectionResult::COULD_NOT_CONNECT;
		}

		boost::asio::read_until(this->socket, this->receiveBuffer, '\n', error);
		if (error)
		{
			std::cerr << error.message() << '\n';
			return ConnectionResult::COULD_NOT_CONNECT;
		}

		std::istream is(&receiveBuffer);
		std::getline(is, message);

		nlohmann::json jReceived{nlohmann::json::parse(message)};

		NetworkCommand receivedCommand{ jReceived["method"].get<NetworkCommand>()};

		if (receivedCommand == NetworkCommand::CONNECTION_SUCCESS)
		{
			return ConnectionResult::SUCCESS;
		}
		else if (receivedCommand == NetworkCommand::CONNECTION_DECLINE)
		{
			DeclineReason declineReason{jReceived["data"]["declineReason"].get<DeclineReason>()};
			if (declineReason == DeclineReason::INVALID_NICKNAME)
			{
				return ConnectionResult::INVALID_NICKNAME;
			}
			else if (declineReason == DeclineReason::EXISTING_NICKNAME)
			{
				return ConnectionResult::NICKNAME_TAKEN;
			}
			else throw std::runtime_error{ "WRONG ANSWER TO CONNECTION" };
		}
		else throw std::runtime_error{ "WRONG ANSWER TO CONNECTION" };

	}
	catch (const std::exception& e)
	{
		std::cout << "ERROR: " << e.what() << "\n";
		return ConnectionResult::COULD_NOT_CONNECT;
	}

	return ConnectionResult::COULD_NOT_CONNECT;
}

