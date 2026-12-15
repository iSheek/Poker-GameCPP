/**
 * @file ServerManager.cpp
 * @brief File containing definition of ServerManager methods
 */
#include "ServerManager.h"
#include "HumanPlayerLogic.h"
#include "NetworkPlayerChannel.h"
#include <boost/asio.hpp>
#include <optional>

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
	std::shared_ptr<tcp::socket> pSocket{ std::make_shared<tcp::socket>(this->io_context) };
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

bool ServerManager::acceptPlayers()
{
	std::cout << "Waiting for players...\n";
	startAccepting();
	io_context.run();
	acceptor.close();
	return static_cast<int>(this->playerNodes.size()) == this->playerCount;
}

void ServerManager::startGame(int startingChips)
{

	for (const auto& node : this->playerNodes)
	{
		auto pNetworkPlayerChannel = std::make_shared<NetworkPlayerChannel>(node.socket);
		auto pPlayer = std::make_shared<HumanPlayerLogic>(startingChips, pNetworkPlayerChannel);

		pPlayer->setPlayerName(node.playerInfo.name);

		this->manager.addPlayer(pPlayer);
		this->manager.addOutputHandler(pNetworkPlayerChannel);
	}

	manager.shufflePlayers();
	while (true)
	{
		this->manager.playRound();
	}
}

void ServerManager::stop()
{
	io_context.stop();
}
