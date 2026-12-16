#pragma once

/**
 * @file ServerManager.h
 * @brief File containing declaration of ServerManager class
 */

#include "PlayerNode.h"
#include "TexasHoldemManager.h"
#include "NetworkPlayerChannel.h"
#include <boost/asio.hpp>
#include <nlohmann/json.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <stop_token>


using json = nlohmann::json;

/**
 * @brief Class representing the main manager of the game for server
 * 
 * @details This class' role is to prepare for the connection of the player and after everyone are connected, 
 *	letting the TexasHoldemManager object to handle the game
 */
class ServerManager
{
private:
	std::vector<PlayerNode> playerNodes{};		///< vector containing socket and info from every player
	int playerCount{};							///< number of players
	boost::asio::io_context ioContext;			///< context from Boost.Asio that allows for I/O operations
	boost::asio::ip::tcp::acceptor acceptor;	///< acceptor for TCP connection
	TexasHoldemManager manager;					///< manager of the game 

	/**
	* @brief Helper method that starts accepting connections asynchronously, chains another accept until there is enough players or until operation is aborted
	*/
	void startAccepting();
public:

	/**
	* @brief Public constructor of ServerManager
	* @throws boost::system::system_error if port is already occupied
	* @param[in] playerCount amount of players that will be connected
	* @param[in] port server's port
	*/
	ServerManager(int playerCount, int port) :
		playerCount(playerCount),
		acceptor(ioContext, tcp::endpoint(tcp::v4(), port), false), // turning off reuse address to block port hijacking when hosting two games at the same time on the same port
		manager(nullptr)
	{}

	/**
	* @brief Method that starts accepting players to the server
	* 
	* @details After invoking it accepts players, and it's blocked until there is enough players or stop() is called, after return the acceptor is closed
	* @return true if there is correct number of players connected, false if stopped with stop() before there is enough players connected
	*/
	bool acceptPlayers();

	/**
	* @brief Method that sets everything up for game manager
	* 
	* @details It prepares every node for each player and adds every player to the TexasHoldemManager object
	* after that is done, the game starts and game manager is controlling the flow of the game, TODO it doesn't return normally only when exception is caught
	* 
	* @param startingChips amount of starting chips of every player
	* @param stopToken stop_token that is used for stopping the game loop if stop is requested
	* 
	*/
	void startGame(int startingChips, std::stop_token stopToken);

	/**
	* @brief Method that stops the connection context
	* @details It is thread-safe, it stops acceptPlayers TODO and doesn't stop current game
	*/
	void stop();
};
