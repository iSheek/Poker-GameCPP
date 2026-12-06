#pragma once

#include "GameEndStatus.h"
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
		default:
			toReturn = "ERRORSTATUS";
			break;
		}
		return toReturn;
	}
}