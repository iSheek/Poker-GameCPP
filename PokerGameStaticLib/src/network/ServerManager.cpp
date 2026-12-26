/**
 * @file ServerManager.cpp
 * @brief File containing definition of ServerManager methods
 */
#include "network/ServerManager.h"
#include "player/HumanPlayerLogic.h"
#include "network/NetworkPlayerChannel.h"
#include "utils/NickUtils.h"
#include "network/NetworkCommands.h"
#include <boost/asio.hpp>
#include <nlohmann/json.hpp>
#include <optional>
#include <stdexcept>

namespace
{
	/**
	* @brief Helper function that reads PublicPlayerInfo from the socket
	* @details The read operation is blocking, @note blocking read: a client that connects and sends nothing blocks accepting other players
	* @param socket socket from where data will be read
	* @return data read from the socket, or nullopt if something goes wrong
	*/
	std::optional<PublicPlayerInfo> readInfoFromSocket(tcp::socket& socket)
	{
		boost::system::error_code error;
		boost::asio::streambuf receiveBuffer;
		boost::asio::read_until(socket, receiveBuffer, '\n', error);
		if (error)
		{
			std::cout << "ERROR: " << error.message() << '\n';
			return std::nullopt;
		}

		std::istream is(&receiveBuffer);
		std::string message;
		std::getline(is, message);

		try {
			json jReceived = json::parse(message);

			PublicPlayerInfo playerInfo = jReceived.get<PublicPlayerInfo>();
			return playerInfo;
		}
		catch (const std::exception& e)
		{
			std::cout << "ERROR: " << e.what() << '\n';
			return std::nullopt;
		}
	}

	/**
	* @brief Helper function that sends answer to join request
	* @param socket reference to existing socket
	* @param declineReason optional value of the DeclineReason
	* @return true if answer was sent successfully
	*/
	bool sendAnswerToJoinRequest(tcp::socket& socket, std::optional<DeclineReason> declineReason)
	{
		nlohmann::json jSend{};

		if (declineReason.has_value())
		{
			jSend["method"] = NetworkCommand::CONNECTION_DECLINE;
			jSend["data"]["declineReason"] = declineReason.value();
		}
		else
		{
			jSend["method"] = NetworkCommand::CONNECTION_SUCCESS;
		}
		
		std::string serializedData{ jSend.dump() + '\n' };

		boost::system::error_code error;
		boost::asio::write(socket, boost::asio::buffer(serializedData), error);
		if (error)
		{
			std::cerr << error.message() << '\n';
			return false;
		}
		return true;
	}

}

void ServerManager::startAccepting()
{
	std::shared_ptr<tcp::socket> pSocket{ std::make_shared<tcp::socket>(this->ioContext) };
	acceptor.async_accept(*pSocket, [this, pSocket](const boost::system::error_code& error) {
		
		if (error == boost::asio::error::operation_aborted)
		{
			return;
		}
		
		std::optional<PublicPlayerInfo> playerInfo{ std::nullopt };
		if (!error)
		{
			playerInfo = readInfoFromSocket(*pSocket);

		}

		if (playerInfo.has_value())
		{
			std::optional<DeclineReason> declineReason{};
			if (!NickUtils::isNickValid(playerInfo.value().name))
			{
				declineReason.emplace(DeclineReason::INVALID_NICKNAME);
			}
			else if(std::any_of(playerNodes.begin(), playerNodes.end(),
				[&playerInfo](const PlayerNode& a) {return a.playerInfo.name == playerInfo.value().name; }))
			{
				declineReason.emplace(DeclineReason::EXISTING_NICKNAME);
			}
			if(sendAnswerToJoinRequest(*pSocket, declineReason) && !declineReason.has_value())
			{
				PlayerNode playerNode;
				playerNode.socket = pSocket;
				playerNode.playerInfo = playerInfo.value();
				this->playerNodes.push_back(playerNode);
			}
			
		}

		std::cout << "Waiting for players " << this->playerNodes.size()
			<< "/" << playerCount << std::endl;

		if (static_cast<int>(this->playerNodes.size()) < this->playerCount) startAccepting();
	});

	
}

void ServerManager::handleEliminatedPlayers()
{
	for (auto& session : playersInSession )
	{
		if (session.hasEndedTheGame) continue;

		if(session.pNetworkChannel->getIsConnectionLost())
		{
			bool isPlayerRemoved{ manager.removePlayer(session.pHumanPlayer) };
			if (isPlayerRemoved) std::cerr << "PLAYER " << session.pHumanPlayer->getPlayerName() << " REMOVED!" << '\n';
			session.hasEndedTheGame = true;
		}
		else if (session.pHumanPlayer->getChips() == 0)
		{
			session.hasEndedTheGame = true;
		}
	}
}

bool ServerManager::acceptPlayers()
{
	std::cout << "Waiting for players...\n";
	startAccepting();
	ioContext.run();
	acceptor.close();
	return static_cast<int>(this->playerNodes.size()) == this->playerCount;
}

void ServerManager::startGame(int startingChips, std::stop_token stopToken)
{

	for (const auto& node : this->playerNodes)
	{
		auto pNetworkPlayerChannel = std::make_shared<NetworkPlayerChannel>(node.socket, ioContext, stopToken);
		auto pPlayer = std::make_shared<HumanPlayerLogic>(startingChips, pNetworkPlayerChannel);

		pPlayer->setPlayerName(node.playerInfo.name);

		this->manager.addPlayer(pPlayer);
		this->manager.addOutputHandler(pNetworkPlayerChannel);

		PlayerSession playerSession
		{
			.pHumanPlayer = pPlayer,
			.pNetworkChannel = pNetworkPlayerChannel
		};
		playersInSession.push_back(playerSession);
	}

	playerNodes.clear();

	manager.shufflePlayers();
	try {
		while (!stopToken.stop_requested() && manager.getCurrentPlayerCount() > 1)
		{
			this->manager.playRound();
			handleEliminatedPlayers();
		}

		if (!stopToken.stop_requested())
		{
			for (auto& player : playersInSession )
			{
				if (player.pNetworkChannel->getIsConnectionLost()) continue;
				bool hasWon{ false };
				if (!player.hasEndedTheGame)
				{
					hasWon = true;
				}
				player.pNetworkChannel->sendGameEnded(hasWon);
				player.hasEndedTheGame = true;
			}
		}

	}
	catch (const ServerStoppedException& sse)
	{
		std::cerr << sse.what() << '\n';
		return;
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << '\n';
		return;
	}
}

void ServerManager::stop()
{
	ioContext.stop();
}
