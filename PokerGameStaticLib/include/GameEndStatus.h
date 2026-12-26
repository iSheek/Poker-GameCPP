#pragma once
/**
* @file GameEndStatus.h
* @brief File containing enum class of statuses for ending the game
*/

/**
* @brief Enum containing statuses of how the game ended
*/
enum class GameEndStatus
{
	WIN,
	LOSE,
	INTERRUPTED,
	CONNECTION_LOST,
	FAILED_TO_CONNECT,
	FAILED_TO_HOST,
	NICKNAME_TAKEN,
	INVALID_NICKNAME,
	UNEXPECTED_ERROR
};