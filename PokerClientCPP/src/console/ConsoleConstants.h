/**
 * @file ConsoleConstants.h
 * @brief File containing constexpr values for console input/output
 */
#pragma once

#include "manager/TexasHoldemManager.h"

inline constexpr int MAX_LOGS_IN_CONSOLE = 10;
inline constexpr int MAX_LINE_LENGTH = 80;
inline constexpr char CARD_OUTLINE_CHARACTER = '#';
inline constexpr int CARD_WIDTH = 9;
inline constexpr int CARD_LENGTH = 7;
inline constexpr int MAX_COMMUNITY_CARDS = 5;
inline constexpr int STARTING_Y_FOR_COMMUNITY_CARDS = 8;
inline constexpr int STARTING_Y_FOR_PLAYER_CARDS = STARTING_Y_FOR_COMMUNITY_CARDS + (2 * CARD_LENGTH);
inline constexpr int MAX_PLAYERS_CARDS = 2;
inline constexpr int STARTING_X_FOR_PLAYERS_INFO = 3;
inline constexpr int Y_FOR_PLAYERS_INFO = 2;
inline constexpr int STARTING_X_FOR_LOGS = 70;
inline constexpr int STARTING_Y_FOR_LOGS = 10;

inline constexpr int CONSOLE_MIN_PLAYERS = 2;
inline constexpr int CONSOLE_MAX_PLAYERS = 4;


static_assert (CONSOLE_MIN_PLAYERS == MINIMUM_PLAYERS);
static_assert (CONSOLE_MAX_PLAYERS <= MAXIMUM_PLAYERS);