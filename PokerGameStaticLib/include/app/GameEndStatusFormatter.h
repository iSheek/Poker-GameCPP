#pragma once
/**
 * @file GameEndStatusFormatter.h
 * @brief File containing declaration of GameEndStatusFormatter namespace
 */
#include "app/GameEndStatus.h"
#include <string>

namespace GameEndStatusFormatter
{
	inline std::string getStringFromStatus(const GameEndStatus& status)
	{
		std::string toReturn{};
		switch (status)
		{
		case GameEndStatus::WIN:
			toReturn = "WIN";
			break;
		case GameEndStatus::LOSE:
			toReturn = "LOSE";
			break;
		case GameEndStatus::INTERRUPTED:
			toReturn = "INTERRUPTED";
			break;
		case GameEndStatus::CONNECTION_LOST:
			toReturn = "CONNECTION LOST";
			break;
		case GameEndStatus::FAILED_TO_CONNECT:
			toReturn = "FAILED TO CONNECT";
			break;
		case GameEndStatus::FAILED_TO_HOST:
			toReturn = "FAILED TO HOST";
			break;
		case GameEndStatus::NICKNAME_TAKEN:
			toReturn = "NICKNAME IS ALREADY TAKEN";
			break;
		case GameEndStatus::INVALID_NICKNAME:
			toReturn = "INVALID NICKNAME";
			break;
		case GameEndStatus::UNEXPECTED_ERROR:
			toReturn = "UNEXPECTED ERROR";
			break;
		}
		return toReturn;
	}
}