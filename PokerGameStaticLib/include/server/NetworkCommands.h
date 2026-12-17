/**
 * @file NetworkCommands.h
 * @brief File containing declaration of NetworkCommand enum
 */
#pragma once

#include <nlohmann/json.hpp>

/**
 * @brief Enum class representing commands sent over the network
 */
enum class NetworkCommand
{
	UNKNOWN = -1,
	RENDER_TABLE = 0,
	REQUEST_ACTION,
	ON_PLAYER_ACTION,
	ON_COMMUNITY_CARD_DEALT,
	ON_SHOWDOWN,
	GAME_ENDED,
	CONNECTION_DECLINE,
	CONNECTION_SUCCESS
};

NLOHMANN_JSON_SERIALIZE_ENUM(NetworkCommand, {
	{NetworkCommand::UNKNOWN, "unknown"},
	{NetworkCommand::RENDER_TABLE, "renderTable"},
	{NetworkCommand::REQUEST_ACTION, "requestAction"},
	{NetworkCommand::ON_PLAYER_ACTION, "onPlayerAction"},
	{NetworkCommand::ON_COMMUNITY_CARD_DEALT, "onCommunityCardDealt"},
	{NetworkCommand::ON_SHOWDOWN, "onShowdown"},
	{NetworkCommand::GAME_ENDED, "gameEnded"},
	{NetworkCommand::CONNECTION_DECLINE, "connectionDecline"},
	{NetworkCommand::CONNECTION_SUCCESS, "connectionSuccess"}
	})



enum class DeclineReason
{
	UNKNOWN,
	INVALID_NICKNAME,
	EXISTING_NICKNAME
};

NLOHMANN_JSON_SERIALIZE_ENUM(DeclineReason, {
	{DeclineReason::UNKNOWN, "unknown"},
	{DeclineReason::INVALID_NICKNAME, "invalidNickname"},
	{DeclineReason::EXISTING_NICKNAME, "existingNickname"}
	})