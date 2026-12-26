#pragma once
/**
* @file LibConstants.h
* @brief File containing constants for the library
*/

#include <string_view>

namespace LibConstants
{
	// used in creating bots
	inline constexpr std::string_view BOT_PREFIX{ "BOT " };
	
	// this max is for everything (even bots use this rule)
	inline constexpr int MAX_NICK_LENGTH{ 12 };

	// in debug 10 sec, otherwise 30 sec
#ifndef NDEBUG
	inline constexpr double MOVE_TIMER_SECONDS{ 10.0 };
#else 
	inline constexpr double MOVE_TIMER_SECONDS{ 30.0 };
#endif // !NDEBUG

}