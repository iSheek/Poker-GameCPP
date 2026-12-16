
/**
 * @file NetworkPlayerChannel.cpp
 * @brief File containing definition of NetworkPlayerChannel's methods
 */


#include "NetworkPlayerChannel.h"
#include "NetworkCommands.h"
#include <boost/asio.hpp>
#include <nlohmann/json.hpp>
#include <iostream>
#include <string>
#include <chrono>


PlayerAction NetworkPlayerChannel::requestAction(const TableState& tableState, const PlayerState& playerState)
{
    if (isConnectionLost)
    {
        return PlayerAction{.actionType = ActionType::FOLD};
    }

    nlohmann::json jSend;
    jSend["method"] = NetworkCommand::REQUEST_ACTION;
    jSend["data"]["tableState"] = tableState;
    jSend["data"]["playerState"] = playerState;

    std::string serializedData = jSend.dump() + "\n";
    boost::system::error_code error;
    boost::asio::write(*this->pSocket, boost::asio::buffer(serializedData), error);

    if (error)
    {
        std::cout << "ERROR: " << error.message() << "\n";
        isConnectionLost = true;
        return PlayerAction{ .actionType = ActionType::FOLD };
    }

    boost::asio::streambuf receiveBuffer;
    bool isReadReady{ false };

    boost::asio::async_read_until(*this->pSocket, receiveBuffer, '\n', [&isReadReady, &error](const boost::system::error_code& lambdaError, std::size_t) {
        error = lambdaError;
        isReadReady = true;
        });

    ioContextRef.restart();

    // during exception read is unfinished and lambda have reference to local variables, but it is safe because context won't run again
    while (!isReadReady)
    {
        ioContextRef.run_for(std::chrono::milliseconds(100));
        if (stopToken.stop_requested())
        {
            throw ServerStoppedException{ "SERVER STOPPED" };
        }
    }

    if (error)
    {
        std::cout << "ERROR: " << error.message() << "\n";
        isConnectionLost = true;
        return PlayerAction{ .actionType = ActionType::FOLD };
    }

    std::istream is(&receiveBuffer);

    std::string message;
    std::getline(is, message);

    try
    {
        nlohmann::json jReceived = nlohmann::json::parse(message);
        PlayerAction actionToReturn = jReceived.get<PlayerAction>();
        return actionToReturn;
    }
    catch (const std::exception& e)
    {
        std::cout << "ERROR: " << e.what() << "\n";
        return PlayerAction{ .actionType = ActionType::FOLD };
    }



}

void NetworkPlayerChannel::onPlayersCardDealt(const Card& card)
{

}

using nlohmann::json;

void NetworkPlayerChannel::sendStringToSocket(std::string_view serializedData)
{
    if (isConnectionLost) return;
    boost::system::error_code error;
    boost::asio::write(*pSocket, boost::asio::buffer(serializedData), error);
    if (error)
    {
        isConnectionLost = true;
        std::cout << "ERROR: " << error.message() << "\n";
    }
}

void NetworkPlayerChannel::onCommunityCardDealt(const Card& card)
{
    json jSend{};

    jSend["method"] = NetworkCommand::ON_COMMUNITY_CARD_DEALT;
    jSend["data"]["card"] = card;

    std::string serializedData = jSend.dump() + "\n";
    sendStringToSocket(serializedData);
}

void NetworkPlayerChannel::onPlayerAction(const std::string& playerName, const PlayerAction& action)
{
    json jSend{};

    jSend["method"] = NetworkCommand::ON_PLAYER_ACTION;
    jSend["data"]["playerName"] = playerName;
    jSend["data"]["playerAction"] = action;

    std::string serializedData = jSend.dump() + "\n";
    sendStringToSocket(serializedData);
}

void NetworkPlayerChannel::onShowdown(const ShowdownResult& showdownResult)
{
    json jSend{};

    jSend["method"] = NetworkCommand::ON_SHOWDOWN;
    jSend["data"]["showdownResult"] = showdownResult;

    std::string serializedData = jSend.dump() + "\n";
    sendStringToSocket(serializedData);
}

void NetworkPlayerChannel::renderTable(const TableState& tableState, const std::vector<PublicPlayerInfo>& publicPlayersInfo)
{
    json jSend{};

    jSend["method"] = NetworkCommand::RENDER_TABLE;
    jSend["data"]["tableState"] = tableState;
    jSend["data"]["publicPlayersInfo"] = publicPlayersInfo;

    std::string serializedData = jSend.dump() + "\n";
    sendStringToSocket(serializedData);
}

void NetworkPlayerChannel::sendGameEnded(bool didWin)
{
    if (isConnectionLost) return;

    json jSend{};
    jSend["method"] = NetworkCommand::GAME_ENDED;
    jSend["data"]["didWin"] = didWin;

    std::string serializedData = jSend.dump() + "\n";
    sendStringToSocket(serializedData);
}

