#pragma once

#include <string_view>

namespace LibConstants
{
	// used in creating bots
	inline constexpr std::string_view BOT_PREFIX{ "BOT " };
	
	// this max is for everything (even bots use this rule)
	inline constexpr int MAX_NICK_LENGTH{ 12 };

	inline constexpr float MOVE_TIMER_SECONDS{ 30.0f };
}