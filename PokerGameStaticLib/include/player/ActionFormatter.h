#pragma once
/**
 * @file ActionFormatter.h
 * @brief File containing declaration of ActionFormatter namespace
 */
#include <string>
#include "player/PlayerAction.h"

namespace ActionFormatter
{
	inline std::string getStringFromAction(const ActionType& action)
	{
		std::string toReturn{};
		switch (action)
		{
		case ActionType::NONE:
			toReturn = "NONE";
			break;
		case ActionType::FOLD:
			toReturn = "FOLD";
			break;
		case ActionType::CHECK:
			toReturn = "CHECK";
			break;
		case ActionType::CALL:
			toReturn = "CALL";
			break;
		case ActionType::RAISE:
			toReturn = "RAISE";
			break;
		default:
			toReturn = "ERRORACTION";
			break;
		}
		return toReturn;
	}
}