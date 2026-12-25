#pragma once

/**
 * @file GUIConstants.h
 * @brief File containing constant values for GUI
 */

#include "LibConstants.h"
#include "HandScore.h"
#include "Cards.h"
#include <glm/glm.hpp>
#include <imgui.h>
#include <array>
#include <string>
#include <limits>
#include <cstdint>

namespace GUIConstants
{
	using Cstr = const char*;

	inline constexpr ImVec4 TABLE_COLOR{ ImVec4(0.207f, 0.395f, 0.3f, 1.00f) };

	inline constexpr int MIN_PLAYERS{ 2 };
	inline constexpr int MAX_PLAYERS{ 8 };
	static_assert(MIN_PLAYERS <= MAX_PLAYERS);

	inline constexpr int MIN_STARTING_CHIPS{ 100 };
	inline constexpr int MAX_STARTING_CHIPS{ 10'000 };

	inline constexpr int MIN_PORT{ 1024 };	// 1024 since ports lower than that are used for OS
	inline constexpr int MAX_PORT{std::numeric_limits<std::uint16_t>::max()}; // uint16_max since boost.asio takes unsigned short for port

	inline constexpr size_t ADDRESS_BUFFER_SIZE{ 128 };

	inline constexpr float UI_TEXT_SIZE{ 8 };	// size in virtual size used for ImGui text

	/**
	* @brief shader names for ResourceManager
	*/
	namespace ShaderProgramNames {
		inline constexpr Cstr SPRITE_PROGRAM { "sprite" };
	}

	/**
	* @brief texture names for ResourceManager
	*/
	namespace TextureNames {
		inline constexpr Cstr CARDS_ATLAS{ "pokeratlas" };
		inline constexpr Cstr CHIP_TEXTURE{ "chip" };
		inline constexpr Cstr CARD_FRAME{ "cardframe" };
	}

	/**
	* @brief uniform names in shaders
	*/
	namespace UniformNames {
		inline constexpr Cstr MODEL_MATRIX_NAME{ "model" };
		inline constexpr Cstr PROJECTION_MATRIX_NAME{ "projection" };
		inline constexpr Cstr TEXTURE_NAME_IN_SHADER{ "texture1" };
		inline constexpr Cstr MULTIPLIER_NAME_IN_SHADER{ "multiplier" };
		inline constexpr Cstr UVRECT_NAME_IN_SHADER{ "uvrect" };
		inline constexpr Cstr B_WHITE_EXCEPTION_IN_SHADER{ "whiteException" };
	}

	/**
	* @brief target resolution of graphics
	*/
	namespace VirtualResolution
	{
		// 640x360
		inline constexpr float left{ 0.0f };
		inline constexpr float right{ 640.f };
		inline constexpr float bottom{ 0.0f };
		inline constexpr float up{ 360.0f };

		inline constexpr int WIDTH{ static_cast<int>(right) };
		inline constexpr int HEIGHT{ static_cast<int>(up) };
	};


	namespace Menu
	{
		inline constexpr float WIDTH{ 300.0f };
		inline constexpr float HEIGHT{ 200.0f };
		static_assert(WIDTH <= VirtualResolution::WIDTH);
		static_assert(HEIGHT <= VirtualResolution::HEIGHT);
		
		inline constexpr Cstr SINGLEPLAYER_BUTTON_TEXT{ "SINGLEPLAYER" };
		inline constexpr Cstr MULTIPLAYER_BUTTON_TEXT{ "MULTIPLAYER" };
		inline constexpr Cstr JOIN_BUTTON_TEXT{ "JOIN" };
		inline constexpr Cstr HOST_BUTTON_TEXT{ "HOST" };
		inline constexpr Cstr SETTINGS_BUTTON_TEXT{ "SETTINGS" };
		inline constexpr Cstr EXIT_BUTTON_TEXT{ "EXIT" };
		inline constexpr Cstr ADDRESS_LABEL{ "SERVER ADDRESS" };

		inline constexpr Cstr NICKNAME_LABEL{ "NICKNAME" };
		inline constexpr Cstr BOT_COUNT_LABEL{ "BOT COUNT" };
		inline constexpr Cstr PLAYER_COUNT_LABEL{ "PLAYERS" };
		inline constexpr Cstr STARTING_CHIPS_LABEL{ "STARTING CHIPS" };
		inline constexpr Cstr PORT_LABEL{ "PORT" };
	
		inline constexpr Cstr START_LABEL{ "START" };
		inline constexpr Cstr BACK_LABEL{ "BACK" };

		inline constexpr Cstr APPLY_LABEL{ "APPLY" };

		inline constexpr Cstr EMPTY_ADDRESS_MESSAGE{ "ERROR ADDRESS FIELD IS EMPTY" };

		inline constexpr Cstr FULLSCREEN_CHECKBOX_TEXT{ "FULLSCREEN" };
	
		inline constexpr float FONT_MULTIPLIER{ 1.5f };
		static_assert(FONT_MULTIPLIER > 0.0f);
	}

	/**
	* @brief names of folders
	*/
	namespace FolderNames
	{
		inline constexpr Cstr RESOURCES_FOLDER_NAME{ "res" };
		inline constexpr Cstr TEXTURES_FOLDER_NAME{ "textures" };
		inline constexpr Cstr SHADERS_FOLDER_NAME{ "shaders" };
	}

	/**
	* @brief names of files
	*/
	namespace FileNames {
		inline constexpr Cstr SPRITE_VERTEX_SHADER{ "vsprite.shader" };
		inline constexpr Cstr SPRITE_FRAGMENT_SHADER{ "fsprite.shader" };

		inline constexpr Cstr CARDS_ATLAS_FILE{ "cardsatlas.png" };
		inline constexpr Cstr CHIP_TEXTURE_FILE{ "chipsprite.png" };
		inline constexpr Cstr CARD_FRAME_TEXTURE_FILE{ "cardframe.png" };
	
		inline constexpr Cstr ICON_16_FILE{ "icon_16.png" };
		inline constexpr Cstr ICON_32_FILE{ "icon_32.png" };
		inline constexpr Cstr ICON_256_FILE{ "icon_256.png" };
		
		inline constexpr std::array<Cstr, 3> ICON_FILES_NAMES{ ICON_16_FILE, ICON_32_FILE, ICON_256_FILE };

	}

	/**
	* @brief settings for GLFW
	*/
	namespace WindowSettings
	{
		inline constexpr unsigned int SCR_WIDTH = 1280;
		inline constexpr unsigned int SCR_HEIGHT = 720;
		inline constexpr Cstr WINDOW_NAME = "PokerGame";
	}

	inline constexpr int MAX_RESOLUTION_MULTIPLIER{ 3 };
	static_assert((MAX_RESOLUTION_MULTIPLIER * VirtualResolution::WIDTH) == 1920);
	static_assert((MAX_RESOLUTION_MULTIPLIER * VirtualResolution::HEIGHT) == 1080);

	inline constexpr int DEFAULT_RESOLUTION_MULTIPLIER{ WindowSettings::SCR_WIDTH / VirtualResolution::WIDTH };
	static_assert(DEFAULT_RESOLUTION_MULTIPLIER >= 1 && DEFAULT_RESOLUTION_MULTIPLIER <= MAX_RESOLUTION_MULTIPLIER);
	static_assert(WindowSettings::SCR_WIDTH % VirtualResolution::WIDTH == 0);

	namespace SpriteConstants
	{
		inline constexpr float SHADOW_X_OFFSET{ 2.0f };
		inline constexpr float SHADOW_Y_OFFSET{ -2.0f };
		inline constexpr glm::vec4 SHADOW_MULTIPLIER{0.0f, 0.0f, 0.0f, 0.4f};

		inline constexpr glm::vec4 FRAME_MULTIPLIER{ 0.824f, 0.684f, 0.215f, 0.8f}; // gold

		inline constexpr float CARD_CELL_WIDTH{ 64.0f };
		inline constexpr float CARD_CELL_HEIGHT{ 64.0f };

		inline constexpr int HEARTS_SUIT_ROW_IN_ATLAS{ 0 };
		inline constexpr int DIAMONDS_SUIT_ROW_IN_ATLAS{ 1 };
		inline constexpr int CLUBS_SUIT_ROW_IN_ATLAS{ 2 };
		inline constexpr int SPADES_SUIT_ROW_IN_ATLAS{ 3 };
		inline constexpr int CARD_BACK_ROW_IN_ATLAS{ 1 };
		inline constexpr int CARD_BACK_COLUMN_IN_ATLAS{ 13 };


		inline constexpr int CHIP_WIDTH_FROM_TEXTURE{ 16 };
		inline constexpr int CHIP_HEIGHT_FROM_TEXTURE{ 14 };

		inline constexpr float CARDS_ATLAS_WIDTH{ 896.0f };
		inline constexpr float CARDS_ATLAS_HEIGHT{ 256.0f };


		inline constexpr int CARD_VISIBLE_WIDTH{42};
		inline constexpr int CARD_VISIBLE_HEIGHT{60};

	}

	namespace Chips{
		struct Denomination
		{
			int value{};
			glm::vec4 color{};
		};
		inline constexpr glm::vec4 WHITE{ glm::vec4(1.0f, 1.0f, 1.0f, 1.0f) };
		inline constexpr glm::vec4 PURPLE{ glm::vec4(0.62f, 0.35f, 0.85f, 1.0f) };
		inline constexpr glm::vec4 RED{ glm::vec4(0.90f, 0.20f, 0.22f, 1.0f) };
		inline constexpr glm::vec4 GREEN{ glm::vec4(0.25f, 0.75f, 0.35f, 1.0f) };
		inline constexpr glm::vec4 BLUE{ glm::vec4(0.22f, 0.45f, 0.90f, 1.0f) };
		inline constexpr glm::vec4 BLACK{ glm::vec4(0.22f, 0.22f, 0.25f, 1.0f) };

		inline constexpr std::array<Denomination, 6> DENOMINATIONS{
			Denomination{100, BLACK},	
			Denomination{50, BLUE},
			Denomination{20, GREEN},
			Denomination{10, RED},
			Denomination{5, PURPLE},
			Denomination{1, WHITE}
		};

		// assertion that checks if DENOMINATIONS is in descending order
		static_assert([](const std::array<Denomination, DENOMINATIONS.size()> denominations)
		{
			for (size_t i{ 1 }; i < denominations.size(); ++i)
			{
				if (denominations[i - 1].value > denominations[i].value) continue;
				return false;
			}
			return true;
		}(DENOMINATIONS));


		inline constexpr int STACK_STEP{ 2 };
		inline constexpr int MAX_CHIPS_IN_COLUMN{ 10 };
		inline constexpr int COLUMN_GAP{ 2 };
		inline constexpr int FRONT_ROW_PIXEL_OFFSET{ 6 };

		inline constexpr int FRONT_COLUMN_MAX_COUNT{ 2 };
		inline constexpr int BACK_COLUMN_MAX_COUNT{ 3 };

		inline constexpr int MAX_CHIPS_PER_PLAYER{ (FRONT_COLUMN_MAX_COUNT + BACK_COLUMN_MAX_COUNT) * MAX_CHIPS_IN_COLUMN };
	}


	namespace Table
	{
		inline constexpr int COMMUNITY_CARDS_COUNT{ 5 };

		inline constexpr double SHOWDOWN_PAUSE{ 8.0 };		///< pause in seconds
		inline constexpr double NO_SHOWDOWN_PAUSE{ 3.0 };	///< pause in seconds
	}


	namespace TableSlot
	{
		// slot box dimensions (nick + chip counter + cards), base position is a center of this box
		inline constexpr int WIDTH{ 100 };
		inline constexpr int HEIGHT{ 88 };

		
		// virtual dimensions (with Y increases from down edge to up), index 0 is local player, the order follows a clockwise direction
		inline constexpr std::array<glm::vec2, 8> CENTERS_OF_SLOTS
		{
			glm::vec2(187,48),
			glm::vec2(54,120),
			glm::vec2(54,240),
			glm::vec2(187,312),
			glm::vec2(320,312),
			glm::vec2(453,312),
			glm::vec2(586, 240),
			glm::vec2(586,120)
		};

		// row index  = number of players - 2, only N first elements should be used
		inline constexpr std::array<std::array<int, 8>, 7> INDICES_FOR_N_PLAYERS
		{
			std::array<int, 8>{0,4, -1, -1 ,-1 ,-1 ,-1 ,-1 },
			std::array<int, 8>{0,2,6, -1 ,-1 ,-1 ,-1 ,-1},
			std::array<int, 8>{0,2,4,6,-1 ,-1 ,-1, -1 },
			std::array<int, 8>{0,1,3,5,7,-1 ,-1 ,-1 },
			std::array<int, 8>{0,1,2,4,6,7, -1 ,-1},
			std::array<int, 8>{0,1,2,3,5,6,7,-1},
			std::array<int, 8>{0,1,2,3,4,5,6,7}
		};

		// space from slot edge and between text and cards
		inline constexpr int MARGIN{ 2 };

		// text height in virtual px
		inline constexpr int TEXT_HEIGHT{ 10 };

		inline constexpr int BASE_TEXT_HEIGHT{8};
		static_assert(BASE_TEXT_HEIGHT < TEXT_HEIGHT);

		// line already has built-in spacing because TEXT_HEIGHT > BASE_TEXT_HEIGHT
		inline constexpr int LINE_SPACING{ TEXT_HEIGHT };

		/**
		* @brief Namespace with colors used for drawing text with ImGui
		*/
		namespace TEXT_COLOR
		{
			inline constexpr ImU32 IN_GAME_COLOR{IM_COL32( 255,255,255,255) };
			inline constexpr ImU32 FOLDED_COLOR{ IM_COL32(170,170,170,255) };
			inline constexpr ImU32 OUT_OF_GAME_COLOR{ IM_COL32(35,35,35,255) };

			inline constexpr ImU32 POT_WINNER_COLOR{ IM_COL32(230, 205, 90, 255) };

			inline constexpr ImU32 HAS_MOVE_COLOR{ IM_COL32(120, 200, 255, 255) };
		}

		inline constexpr auto OUT_OF_GAME_CHIPS_TEXT{ "OUT" };

		inline constexpr int MAX_TEXT_LINES{ 2 };

		// card number 1 or 2 and returns absolute position (slot center + offset)
		inline constexpr glm::vec2 getCardCenter(glm::vec2 centerOfSlot, int cardNumber)
		{
			assert(cardNumber > 0 && cardNumber < 3);
			centerOfSlot.y -= HEIGHT / 2;
			centerOfSlot.y += MARGIN;
			centerOfSlot.y += SpriteConstants::CARD_VISIBLE_HEIGHT / 2;
			if (cardNumber == 1)
			{
				centerOfSlot.x -= WIDTH / 2;
				centerOfSlot.x += MARGIN;
				centerOfSlot.x += SpriteConstants::CARD_VISIBLE_WIDTH / 2;
			}
			else if (cardNumber == 2)
			{
				centerOfSlot.x += WIDTH / 2;
				centerOfSlot.x -= MARGIN;
				centerOfSlot.x -= SpriteConstants::CARD_VISIBLE_WIDTH / 2;
			}
			return centerOfSlot;
		}

		// returns center of text line first line is nickname, top left of line is calculated using CalcTextSize
		inline constexpr glm::vec2 getTextAnchor(glm::vec2 centerOfSlot, int lineNumber)
		{
			assert(lineNumber > 0);
			centerOfSlot.y += HEIGHT / 2;
			centerOfSlot.y -= MARGIN;
			centerOfSlot.y -= TEXT_HEIGHT / 2;
			centerOfSlot.y -= (lineNumber - 1) * (LINE_SPACING);
			return centerOfSlot;
		}

		// uses getCardCenter() to get midpoint of both cards location at the slot
		inline constexpr glm::vec2 getCardsPlacementCenter(glm::vec2 centerOfSlot)
		{
			glm::vec2 firstCardCenter{ getCardCenter(centerOfSlot, 1) };
			glm::vec2 secondCardCenter{ getCardCenter(centerOfSlot,2) };
			return { (firstCardCenter.x + secondCardCenter.x) / 2 , (firstCardCenter.y + secondCardCenter.y) / 2 };
		}

		inline constexpr int LABEL_TEXT_MARGIN{ 2 };
		inline constexpr int LABEL_TEXT_EDGE_MARGIN{ 2 };

		inline constexpr float LABEL_TEXT_SIZE{ 14 };
		inline constexpr ImU32 LABEL_TEXT_COLOR{ IM_COL32(255,255,255,235) };
		inline constexpr ImU32 LABEL_BACKGROUND_COLOR{ IM_COL32(0,0,0,150) };

		inline constexpr Cstr SPECTATOR_FIRST_LINE{ "SPECTATING" };
		inline constexpr Cstr SPECTATOR_SECOND_LINE{ "ESC - MENU" };

		inline constexpr glm::vec2 MINIMAL_LABEL_BACKGROUND_SIZE{static_cast<float>(TableSlot::WIDTH - (2*TableSlot::MARGIN)), 
			static_cast<float>((LABEL_TEXT_SIZE*2) + LABEL_TEXT_MARGIN + (2*LABEL_TEXT_EDGE_MARGIN))};

		// place to which chip stacks and bets are headed towards
		inline constexpr glm::vec2 CENTER_OF_TABLE(VirtualResolution::WIDTH / 2, VirtualResolution::HEIGHT / 2);

		inline constexpr int HUD_TOP_EDGE{ 72 };
		inline constexpr int COMMUNITY_CARDS_GAP{ 4 };


		inline constexpr int COMMUNITY_CARDS_SLOT_WIDTH{ (Table::COMMUNITY_CARDS_COUNT * SpriteConstants::CARD_VISIBLE_WIDTH) 
			+ ((Table::COMMUNITY_CARDS_COUNT - 1) * COMMUNITY_CARDS_GAP) };

		inline constexpr float RIGHT_COMMUNITY_CARDS_EDGE{CENTER_OF_TABLE.x + (COMMUNITY_CARDS_SLOT_WIDTH / 2)};
		inline constexpr float BOTTOM_COMMUNITY_CARDS_EDGE{CENTER_OF_TABLE.y - (SpriteConstants::CARD_VISIBLE_HEIGHT / 2)};


		namespace Chipstacks
		{
			// box of maximum stack (all possible chips in a ChipStack + shadows), front chips are not counted for X since they are placed in between back chips
			inline constexpr float STACK_BOX_WIDTH{(Chips::BACK_COLUMN_MAX_COUNT * SpriteConstants::CHIP_WIDTH_FROM_TEXTURE)
				+ ((Chips::BACK_COLUMN_MAX_COUNT - 1) * Chips::COLUMN_GAP 
					+ SpriteConstants::SHADOW_X_OFFSET)};
			inline constexpr float STACK_BOX_HEIGHT{(SpriteConstants::CHIP_HEIGHT_FROM_TEXTURE +
				(Chips::STACK_STEP * (Chips::MAX_CHIPS_IN_COLUMN-1))
				+ Chips::FRONT_ROW_PIXEL_OFFSET
				- SpriteConstants::SHADOW_Y_OFFSET)};

			// edges relative to ChipStack position
			inline constexpr float LEFT_EDGE_OFFSET{-SpriteConstants::CHIP_WIDTH_FROM_TEXTURE/2};
			inline constexpr float BOTTOM_EDGE_OFFSET{ -Chips::FRONT_ROW_PIXEL_OFFSET - (SpriteConstants::CHIP_HEIGHT_FROM_TEXTURE / 2) + SpriteConstants::SHADOW_Y_OFFSET };

			// is used for getting center of ChipStack box (since position there is from bottom chip from back leftmost row), ChipStack position = center of the box - offset
			inline constexpr glm::vec2 STACK_BOX_CENTER_OFFSET{ glm::vec2(LEFT_EDGE_OFFSET + (STACK_BOX_WIDTH / 2), 
				BOTTOM_EDGE_OFFSET + (STACK_BOX_HEIGHT / 2)) };

			// gap in px between player chips and player bet
			inline constexpr int STACK_BOX_GAP{ 4 };
		}

		// between 4 and 5 community card and higher than hud top edge
		inline constexpr glm::vec2 POT_STACK_CENTER{CENTER_OF_TABLE.x + (1.5f*(SpriteConstants::CARD_VISIBLE_WIDTH + COMMUNITY_CARDS_GAP)),
		HUD_TOP_EDGE + (2 * Chipstacks::STACK_BOX_GAP) + (Chipstacks::STACK_BOX_HEIGHT/2)};

		// text aligned to the left
		inline constexpr glm::vec2 POT_TEXT_ANCHOR{POT_STACK_CENTER.x + (Chipstacks::STACK_BOX_WIDTH/2) + Chipstacks::STACK_BOX_GAP, POT_STACK_CENTER.y};

		inline constexpr float DEALER_MARKER_RADIUS{TEXT_HEIGHT / 2.0f};

		inline constexpr glm::vec2 getDealerMarkerAnchor(glm::vec2 centerOfSlot)
		{
			return{centerOfSlot.x - (WIDTH/2.0f) + MARGIN + DEALER_MARKER_RADIUS,
			getTextAnchor(centerOfSlot, 1).y};
		}

		inline constexpr Cstr DEALER_MARKER_SYMBOL{ "D" };
		inline constexpr float DEALER_MARKER_SYMBOL_SIZE{ BASE_TEXT_HEIGHT };
		static_assert(DEALER_MARKER_SYMBOL_SIZE <= (2 * DEALER_MARKER_RADIUS));

		inline constexpr ImU32 DEALER_MARKER_BACKGROUND_COLOR{ IM_COL32(240, 240, 240, 255) };
		inline constexpr ImU32 DEALER_MARKER_SYMBOL_COLOR{ IM_COL32(20, 20, 20, 255) };
	}

	namespace Hud
	{
		inline constexpr int SCREEN_EDGE_MARGIN{ 4 };
		inline constexpr int HUD_GAP{ 4 };
		inline constexpr int HUD_TOP_EDGE{ TableSlot::HUD_TOP_EDGE };

		// on the right of our (local player's) slot
		inline constexpr int HUD_LEFT_EDGE{ static_cast<int>(TableSlot::CENTERS_OF_SLOTS[0].x + (TableSlot::WIDTH / 2) + HUD_GAP) };

		// before the slot on the right-down
		inline constexpr int HUD_RIGHT_EDGE{ static_cast<int>(TableSlot::CENTERS_OF_SLOTS[7].x - (TableSlot::WIDTH / 2) - HUD_GAP) };
		inline constexpr int HUD_BOTTOM_EDGE{ SCREEN_EDGE_MARGIN };


		inline constexpr Cstr MIN_BUTTON_TEXT{ "MIN" };
		inline constexpr Cstr HALF_BUTTON_TEXT{ "1/2" };
		inline constexpr Cstr POT_BUTTON_TEXT{ "POT" };
		inline constexpr Cstr ALL_BUTTON_TEXT{ "ALL" };
		inline constexpr Cstr BACK_BUTTON_TEXT{ "BACK" };
		inline constexpr Cstr OK_BUTTON_TEXT{ "OK" };

		inline constexpr float ACTION_BUTTONS_FONT_MULTIPLIER{ 2.0f };

		inline constexpr int MAX_ACTION_BUTTONS{ 3 };

		inline constexpr ImU32 OK_BUTTON_NORMAL_COLOR{ IM_COL32(40, 110, 60, 255) };
		inline constexpr ImU32 OK_BUTTON_HOVERED_COLOR{ IM_COL32(55, 140, 75, 255) };
		inline constexpr ImU32 OK_BUTTON_CLICKED_COLOR{ IM_COL32(30, 90, 50, 255) };

		inline constexpr ImU32 BACK_BUTTON_NORMAL_COLOR{ IM_COL32(70, 70, 75, 255) };
		inline constexpr ImU32 BACK_BUTTON_HOVERED_COLOR{ IM_COL32(90, 90, 95, 255) };
		inline constexpr ImU32 BACK_BUTTON_CLICKED_COLOR{ IM_COL32(55, 55, 60, 255) };


		inline constexpr float SLIDER_WIDTH_PERCENT{ 0.60f };
		static_assert(SLIDER_WIDTH_PERCENT > 0.0f && SLIDER_WIDTH_PERCENT < 1.0f);

		inline constexpr float SLIDER_HEIGHT_PADDING{3.0f};

		inline constexpr Cstr RAISE_TO_TEXT{"RAISE TO: "};
		inline constexpr int MAX_CHIPS_IN_GAME{ MAX_PLAYERS * MAX_STARTING_CHIPS };

		inline std::string getLongestPossibleRaiseToString() 
		{ 
			std::string toReturn{RAISE_TO_TEXT}; 
			toReturn += std::to_string(MAX_CHIPS_IN_GAME);
			return toReturn;
		}

		inline constexpr float RAISE_BUTTONS_GAP{ 12.0f };
		inline constexpr float RAISE_GRID_WIDTH_PERCENT{ 0.65f };
		static_assert(RAISE_GRID_WIDTH_PERCENT < 1.0f && RAISE_GRID_WIDTH_PERCENT > 0.0f);

		inline constexpr float RAISE_SLIDER_FONT_MULTIPLIER{ 1.25f };
		static_assert(RAISE_SLIDER_FONT_MULTIPLIER > 0.0f);

		inline constexpr float RAISE_BUTTONS_FONT_MULTIPLIER{1.5f};
		static_assert(RAISE_BUTTONS_FONT_MULTIPLIER > 0.0f);

		inline constexpr glm::vec2 MIDDLE_HUD_POINT{static_cast<float>((HUD_LEFT_EDGE + HUD_RIGHT_EDGE)/2.0f), static_cast<float>((HUD_TOP_EDGE+HUD_BOTTOM_EDGE)/2.0f)};
		inline constexpr glm::vec2 HUD_SIZE{HUD_RIGHT_EDGE - HUD_LEFT_EDGE, HUD_TOP_EDGE - HUD_BOTTOM_EDGE};

		inline constexpr Cstr SCORE_WINNER_TEXT{ "MAIN POT WINNER: " };
		inline constexpr Cstr SCORE_SPLIT_TEXT{ "SPLIT POT: " };
		inline constexpr Cstr SCORE_SPLIT_PLAYERS_TEXT{ " PLAYERS" };
		inline constexpr Cstr SCORE_WINNING_HAND_TEXT{ "WINNING HAND: " };

		inline constexpr int SCORE_TEXT_SIZE{ 16 };
		inline constexpr ImU32 SCORE_BACKGROUND_COLOR{ IM_COL32(0,0,0,170) };
		inline constexpr ImU32 SCORE_TEXT_COLOR{ IM_COL32(255,255,255,255) };

		namespace LocalHandName
		{
			inline constexpr int CARDS_GAP{ 16 };

			// this constants relies that CENTERS_OF_SLOTS[0] is local player's
			inline constexpr glm::vec2 NAME_ANCHOR
			{ ((TableSlot::getCardCenter(TableSlot::CENTERS_OF_SLOTS[0],1)).x - SpriteConstants::CARD_VISIBLE_WIDTH / 2 - CARDS_GAP),
			((TableSlot::getCardCenter(TableSlot::CENTERS_OF_SLOTS[0], 1)).y) };
			
			inline constexpr float TEXT_SIZE{ 10 };
			static_assert (TEXT_SIZE <= TableSlot::LABEL_TEXT_SIZE);
			
			inline constexpr Cstr FIRST_LINE{ "YOUR HAND:" };
			inline constexpr ImU32 TEXT_COLOR{TableSlot::TEXT_COLOR::POT_WINNER_COLOR};
			inline constexpr ImU32 BACKGROUND_COLOR{ TableSlot::LABEL_BACKGROUND_COLOR };

			inline constexpr int BACKGROUND_WIDTH{ 72 };
			inline constexpr glm::vec2 MINIMAL_BACKGROUND{ BACKGROUND_WIDTH, (2 * TEXT_SIZE) + TableSlot::LABEL_TEXT_MARGIN + (2 * TableSlot::LABEL_TEXT_EDGE_MARGIN) };
			

		}

		namespace MoveTimer
		{
			inline constexpr float TEXT_SIZE{ 16.0f };
			inline constexpr Cstr PREFIX_TEXT{ "TIME: " };
			inline constexpr ImU32 NORMAL_COLOR{ SCORE_TEXT_COLOR };
			inline constexpr ImU32 WARNING_COLOR{ IM_COL32(230,70,70,255) };
			inline constexpr double WARNING_SECONDS{ 5.0 };

			inline constexpr glm::vec2 ANCHOR{ VirtualResolution::right - SCREEN_EDGE_MARGIN, VirtualResolution::up - SCREEN_EDGE_MARGIN - (TEXT_SIZE / 2) };
		}
	}

	namespace EndGameOverlay
	{
		inline constexpr float WIDTH{ 300.0f };
		inline constexpr float HEIGHT{ 200.0f };
		static_assert(WIDTH <= VirtualResolution::WIDTH);
		static_assert(HEIGHT <= VirtualResolution::HEIGHT);

		inline constexpr Cstr LOST_TEXT{ "LOSE! YOU LOST ALL CHIPS" };
		inline constexpr Cstr WIN_TEXT{ "WIN! YOU ARE THE ONLY ONE WITH CHIPS" };
		inline constexpr Cstr RESTART_BUTTON_TEXT{ "RESTART" };
		inline constexpr Cstr MAIN_MENU_BUTTON_TEXT{ "MAIN MENU" };
		inline constexpr Cstr FAILED_TO_CONNECT_TEXT{ "FAILED TO CONNECT" };
		inline constexpr Cstr CONNECTION_LOST_TEXT{ "CONNECTION LOST" };
		inline constexpr Cstr FAILED_TO_HOST_TEXT{ "FAILED TO HOST" };
		inline constexpr Cstr RETRY_BUTTON_TEXT{ "RETRY" };
		inline constexpr Cstr NICKNAME_TAKEN_TEXT{ "NICKNAME IS ALREADY TAKEN" };
		inline constexpr Cstr INVALID_NICKNAME_TEXT{ "INVALID NICKNAME" };
	}

	namespace WaitingForPlayersOverlay
	{
		inline constexpr float WIDTH{ 300.0f };
		inline constexpr float HEIGHT{ 200.0f };
		inline constexpr Cstr WAITING_FOR_PLAYERS_TEXT{ "WAITING FOR PLAYERS..." };
		inline constexpr Cstr CANCEL_BUTTON_TEXT{ "CANCEL" };
	}

	namespace PauseConstants
	{
		inline constexpr float WIDTH{ 300.0f };
		inline constexpr float HEIGHT{ 200.0f };
		static_assert(WIDTH <= VirtualResolution::WIDTH);
		static_assert(HEIGHT <= VirtualResolution::HEIGHT);

		inline constexpr Cstr RESUME_BUTTON_TEXT{ "RESUME" };
		inline constexpr Cstr HELP_BUTTON_TEXT{ "HELP" };
		inline constexpr Cstr BACK_TO_MAIN_MENU_TEXT{ "RETURN TO MAIN MENU" };

		inline constexpr Cstr BACK_BUTTON_TEXT{ "BACK" };
		
		inline constexpr float HELP_CARD_SIZE{ SpriteConstants::CARD_CELL_WIDTH / 2.0f};
		static_assert(SpriteConstants::CARD_CELL_WIDTH == SpriteConstants::CARD_CELL_HEIGHT);
		
		
		struct ExampleHand
		{
			PokerHand hand{PokerHand::HIGH_CARD};
			std::array<Card, 5> exampleCards{};
			Cstr description{};
		};

		inline constexpr std::array<ExampleHand, 10> EXAMPLE_HANDS{ {
				{.hand = PokerHand::HIGH_CARD, .exampleCards = {{
				{.suit = CardSuit::CLUBS, .rank = CardRank::KING},
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::FIVE},
				{.suit = CardSuit::CLUBS, .rank = CardRank::TWO},
				{.suit = CardSuit::HEARTS, .rank = CardRank::SEVEN},
				{.suit = CardSuit::SPADES, .rank = CardRank::JACK}
				}}, .description = "Highest value card"},

				{.hand = PokerHand::ONE_PAIR, .exampleCards = {{
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::FOUR},
				{.suit = CardSuit::CLUBS, .rank = CardRank::NINE},
				{.suit = CardSuit::HEARTS, .rank = CardRank::JACK},
				{.suit = CardSuit::CLUBS, .rank = CardRank::JACK},
				{.suit = CardSuit::CLUBS, .rank = CardRank::FIVE}
				}}, .description = "One pair of cards with the same rank"},

				{.hand = PokerHand::TWO_PAIR, .exampleCards = {{
				{.suit = CardSuit::SPADES, .rank = CardRank::TWO},
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::FIVE},
				{.suit = CardSuit::HEARTS, .rank = CardRank::FIVE},
				{.suit = CardSuit::CLUBS, .rank = CardRank::NINE},
				{.suit = CardSuit::SPADES, .rank = CardRank::NINE}
				}}, .description = "Two pairs of cards with the same rank"},

				{.hand = PokerHand::THREE_OF_A_KIND, .exampleCards = {{
				{.suit = CardSuit::CLUBS, .rank = CardRank::FIVE},
				{.suit = CardSuit::HEARTS, .rank = CardRank::FIVE},
				{.suit = CardSuit::SPADES, .rank = CardRank::FIVE},
				{.suit = CardSuit::HEARTS, .rank = CardRank::THREE},
				{.suit = CardSuit::CLUBS, .rank = CardRank::EIGHT}
				}}, .description = "Three cards with the same rank"},

				{.hand = PokerHand::STRAIGHT, .exampleCards = {{
				{.suit = CardSuit::CLUBS, .rank = CardRank::FIVE},
				{.suit = CardSuit::SPADES, .rank = CardRank::SIX},
				{.suit = CardSuit::CLUBS, .rank = CardRank::SEVEN},
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::EIGHT},
				{.suit = CardSuit::CLUBS, .rank = CardRank::NINE}
				}}, .description = "Five cards of any suit in sequential order"},

				{.hand = PokerHand::FLUSH, .exampleCards = {{
				{.suit = CardSuit::CLUBS, .rank = CardRank::THREE},
				{.suit = CardSuit::CLUBS, .rank = CardRank::QUEEN},
				{.suit = CardSuit::CLUBS, .rank = CardRank::KING},
				{.suit = CardSuit::CLUBS, .rank = CardRank::SEVEN},
				{.suit = CardSuit::CLUBS, .rank = CardRank::FIVE}
				}}, .description = "Five cards of the same suit in any order"},

				{.hand = PokerHand::FULL_HOUSE, .exampleCards = {{
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::ACE},
				{.suit = CardSuit::CLUBS, .rank = CardRank::ACE},
				{.suit = CardSuit::SPADES, .rank = CardRank::ACE},
				{.suit = CardSuit::HEARTS, .rank = CardRank::THREE},
				{.suit = CardSuit::CLUBS, .rank = CardRank::THREE}
				}}, .description = "Three of a kind and one pair"},

				{.hand = PokerHand::FOUR_OF_A_KIND, .exampleCards = {{
				{.suit = CardSuit::HEARTS, .rank = CardRank::KING},
				{.suit = CardSuit::SPADES, .rank = CardRank::KING},
				{.suit = CardSuit::CLUBS, .rank = CardRank::KING},
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::KING},
				{.suit = CardSuit::CLUBS, .rank = CardRank::FIVE}
				}}, .description = "Four cards with the same rank"},

				{.hand = PokerHand::STRAIGHT_FLUSH, .exampleCards = {{
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::FIVE},
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::SIX},
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::SEVEN},
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::EIGHT},
				{.suit = CardSuit::DIAMONDS, .rank = CardRank::NINE}
				}}, .description = "Straight with the same suit"},

				{.hand = PokerHand::ROYAL_FLUSH, .exampleCards = {{
				{.suit = CardSuit::SPADES, .rank = CardRank::ACE},
				{.suit = CardSuit::SPADES, .rank = CardRank::KING},
				{.suit = CardSuit::SPADES, .rank = CardRank::QUEEN},
				{.suit = CardSuit::SPADES, .rank = CardRank::JACK},
				{.suit = CardSuit::SPADES, .rank = CardRank::TEN}
				}}, .description = "Straight flush with ace, king, queen, jack and ten"}
		} };

		static_assert(static_cast<int>(PokerHand::ROYAL_FLUSH) == static_cast<int>(EXAMPLE_HANDS.size()));

		// assertion that checks if array of example cards is in ascending order
		static_assert([](const std::array<ExampleHand, EXAMPLE_HANDS.size()>& hands)
			{
				for (size_t i{ 1 }; i < hands.size(); ++i)
				{
					if (static_cast<int>(hands[i - 1].hand) < static_cast<int>(hands[i].hand)) continue;
					return false;
				}
				return true;
			}(EXAMPLE_HANDS));

	}


}