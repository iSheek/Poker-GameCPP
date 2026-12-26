#pragma once
/**
 * @file NickUtils.h
 * @brief File containing declaration of NickUtils namespace
 */
#include "utils/LibConstants.h"

#include <algorithm>
#include <string>

namespace NickUtils
{
	/**
	* @brief Function that checks whether given nickname is valid
	* @details Valid nickname is a nickname containing only letters, not empty and up to MAX_NICK_LENGTH letters
	* @param nick nickname to be checked
	* @return true if nick is valid
	*/
	inline bool isNickValid(const std::string& nick)
	{
		if (nick.size() > 0 && nick.size() <= LibConstants::MAX_NICK_LENGTH)
		{
			if (std::all_of(nick.begin(), nick.end(), [](char c) {return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')); }))
			{
				return true;
			}
		}
		return false;
	}

	/**
	* @brief Function that returns message that given nickname is invalid 
	* @return string containing message that given nickname is invalid
	*/
	inline std::string getInvalidNickMessage()
	{
		std::string toReturn{ "INVALID NICKNAME (only letters and max "};
		toReturn += std::to_string(LibConstants::MAX_NICK_LENGTH);
		toReturn += " letters)";
		return toReturn;
	}
}
