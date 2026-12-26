/**
 * @file NetworkPlayerChannel.h
 * @brief File containing declaration of NetworkPlayerChannel class
 */
#pragma once


#include "interfaces/IPlayerChannel.h"
#include "network/PlayerNode.h"
#include "manager/TableState.h"
#include "player/PlayerAction.h"
#include "player/PlayerState.h"
#include "cards/Cards.h"
#include <boost/asio.hpp>
#include <memory>
#include <stop_token>
#include <stdexcept>

 /**
  * @brief Class handling input and output from and to server
  *
  * @details This class uses tcp sockets from Boost.Asio for sending information from the users to the server
  */
class NetworkPlayerChannel : public IPlayerChannel
{
private:
	std::shared_ptr<boost::asio::ip::tcp::socket> pSocket{};	///< tcp socket from Boost.Asio
	boost::asio::io_context& ioContextRef;						///< reference to existing io_context
	std::stop_token stopToken{};								///< stop_token used for server's thread
	bool isConnectionLost{ false };								///< flag that indicates whether connection is lost

	/**
	* @brief Private method that sends data to player
	*
	* @param[in] serializedData serialized data from nlohmann::json
	*/
	void sendStringToSocket(std::string_view serializedData);

public:

	/**
	* @brief Constructor for NetworkPlayerChannel
	* @param pSocket shared_ptr to tcp socket
	* @param ioContext existing ioContext of the connection, this context has to live longer than the channel
	* @param stopToken token for the server's thread
	*/
	NetworkPlayerChannel(std::shared_ptr<boost::asio::ip::tcp::socket> pSocket, boost::asio::io_context& ioContext, std::stop_token stopToken) : 
		pSocket(pSocket), ioContextRef(ioContext), stopToken(stopToken) {}

	/**
	 * @copydoc IInputHandler::requestAction(const TableState& tableState, const PlayerState& playerState)
	 * @throws ServerStoppedException when server is stopped
	 */
	PlayerAction requestAction(const TableState& tableState, const PlayerState& playerState) override;


	/**
	 * @copydoc IOutputHandler::onPlayerAction(const std::string& playerName, const PlayerAction& action)
	 *
	 */
	void onPlayerAction(const std::string& playerName, const PlayerAction& action) override;

	/**
	 * @copydoc IOutputHandler::onShowdown(const ShowdownResult& showdownResult)
	 *
	 */
	void onShowdown(const ShowdownResult& showdownResult) override;

	/**
	 * @copydoc IOutputHandler::renderTable(const TableState& tableState, const std::vector<PublicPlayerInfo>& publicPlayersInfo)
	 *
	 */
	void renderTable(const TableState& tableState, const std::vector<PublicPlayerInfo>& publicPlayersInfo) override;

	/**
	* @brief Getter of the isConnectionLost flag
	* @return true if connection is lost
	*/
	bool getIsConnectionLost() const
	{
		return isConnectionLost;
	}

	/**
	* @brief Method that sends info to the player that the game ended
	* @param didWin true if player has won
	*/
	void sendGameEnded(bool didWin);
};

/**
* @brief Custom exception class, that means that the server is stopped during waiting for action
* @details It's thrown when there is a request to stop and it should be caught by ServerManager::startGame
*/
class ServerStoppedException : public std::runtime_error
{
public:
	ServerStoppedException(const char* const message) : runtime_error(message) {}
};