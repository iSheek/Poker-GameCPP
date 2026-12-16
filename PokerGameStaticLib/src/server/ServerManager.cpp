/**
 * @file ServerManager.cpp
 * @brief File containing definition of ServerManager methods
 */
#include "ServerManager.h"
#include "HumanPlayerLogic.h"
#include "NetworkPlayerChannel.h"
#include <boost/asio.hpp>
#include <optional>
#include <stdexcept>

namespace
{
	/**
	* @brief Helper function that reads PublicPlayerInfo from the socket
	* @details The read operation is blocking, TODO async_read_until to prevent client from blocking if he doesn't send info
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
			PlayerNode playerNode;
			playerNode.socket = pSocket;
			playerNode.playerInfo = playerInfo.value();
			this->playerNodes.push_back(playerNode);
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
			session.pNetworkChannel->sendGameEnded(false);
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
			auto it{ std::find_if(playersInSession.begin(), playersInSession.end(), [](const PlayerSession& session) {return !session.hasEndedTheGame; }) };
			if (it != playersInSession.end())
			{
				it->pNetworkChannel->sendGameEnded(true);
				it->hasEndedTheGame = true;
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
