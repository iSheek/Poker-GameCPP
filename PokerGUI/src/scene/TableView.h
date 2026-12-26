#pragma once
/**
 * @file TableView.h
 * @brief File containing declaration of TableView class
 */

#include "rendering/Texture.h"
#include "rendering/Framebuffer.h"
#include "scene/ChipStack.h"
#include "scene/CardObject.h"
#include "player/PublicPlayerInfo.h"
#include "manager/ShowdownResult.h"
#include "scene/PlayerSlot.h"
#include "GUIConstants.h"
#include "manager/TableState.h"
#include "player/PlayerAction.h"

#include <vector>
#include <array>
#include <unordered_map>
#include <string>

/**
* @brief Class representing a view for the table, view is an owner of scene's objects, it's created with first TableStateEvent, it doesn't know anything about OpenGL
*/
class TableView
{
private:
	std::vector<PlayerSlot> playerSlots{};														///< vector containing all PlayerSlots objects
	ChipStack potChipStack;																		///< object representing a stack of chips for the pot
	std::array<CardObject, GUIConstants::Table::COMMUNITY_CARDS_COUNT> communityCards;			///< array for community cards
	int visibleCommunityCards{};																///< information how many community cards are 
	std::string ourNickname{};																	///< local player's nickname (us
	std::unordered_map<std::string, int> nickSlotMap{};											///< map for getting what slot does each nickname have, value is an index for playerSlots (not slot number of the table
	bool isWaitingForNextDeal{ true };															///< flag that tells whether we are waiting for the next deal or not, starts as true (since first event is a start of the deal)
	std::optional<ShowdownResult> showdownResult{};												///< object containing optional results of the showdown
	std::string playerWithCurrentMove{};														///< name of the player who currently has move
	std::string dealerName{};																	///< name of the player who is the dealer
	std::optional<PokerHand> ourCurrentHand{};													///< object holding our current highest hand


	/**
	* @brief Helper method that sets up players' slots
	* @param playerInfos vector of public information of every player
	* @param chipTexture reference to chip's texture
	* @param cardTexture reference to card's atlas texture
	* @param cardFrameTexture reference to card's frame texture
	* @details It uses functions from GUIConstants to place every player into its correct slot, local player always is on the bottom of the screen, 
	* and distance of each player from us is (i + N - ourPosition) % N -> INDICES_FOR_N_PLAYERS[N-2] -> position from CENTERS_OF_SLOTS
	*/
	void setupPlayerSlots(const std::vector<PublicPlayerInfo>& playerInfos, const Texture& chipTexture, const Texture& cardTexture, const Texture& cardFrameTexture);

	/**
	* @brief Helper method that removes all possible highlights
	*/
	void removeAllHighlights();

	/**
	* @brief Helper method that first removes all highlights and after that puts highlights for the local player information or to show highest hand in showdown
	*/
	void refreshHighlight();

	/**
	* @brief Helper method that highlights community cards if found in vector of cards to highlight
	* @param cardsToHighlight vector containing logical cards that will be highlighted
	*/
	void highlightIfCommunityCardOnList(const std::vector<Card>& cardsToHighlight);

	/**
	* @brief Helper method that highlights cards that are in our current highest hand
	*/
	void highlightOurCurrentHand();

public:
	/**
	* @brief Main constructor of the class
	* @param playerInfos vector of public information of every player
	* @param ourNick local player's nickname
	* @param chipTexture reference to chip's texture
	* @param cardTexture reference to card's atlas texture
	* @param cardFrameTexture reference to card's frame texture
	* @details It uses helper function and functions from GUIConstants to create every needed object
	*/
	TableView(const std::vector<PublicPlayerInfo>& playerInfos, const std::string& ourNick, const Texture& chipTexture,
		const Texture& cardTexture, const Texture& cardFrameTexture);


	/**
	* @name Copying and moving
	* We don't want to allow any expensive operation, also for coherency with Application we delete any moving and copying, view is created using emplace with std::optional
	*/
	///@{
	TableView(const TableView& other) = delete;
	TableView(TableView&& other) = delete;
	TableView& operator=(const TableView& other) = delete;
	TableView& operator=(TableView&& other) = delete;
	///@}


	/**
	* @brief Method that updates every existing PlayerSlot
	* @param tableState received tableState from the game engine
	* @param playerInfos received all public player's infos from the game engine
	* @details It also marks those who is out of the game, gives backs of the cards for each player only when a new deal starts, sets up community cards and pot
	* (pot = currentPot - sum of currentBets) because pot contains all bets: both from every and current round
	*/
	void update(const TableState& tableState, const std::vector<PublicPlayerInfo>& playerInfos);

	/**
	* @brief Method that appends to the sprites vector all sprites from the TableView
	* @param allSpritesData vector containing all sprites to be drawn
	*/
	void appendSprites(std::vector<SpriteDrawData>& allSpritesData) const;

	/**
	* @brief Method that is used to end the deal, it changes isWaitingForNextDeal flag to true
	* @details It's called during ShowdownEvent,it doesn't clear anything, back of the cards are shown after next update 
	*/
	void endDeal()
	{
		for (auto& playerSlot : playerSlots)
		{
			playerSlot.clearLastAction();
		}
		isWaitingForNextDeal = true;
	}

	/**
	* @brief Method that sets our (local player's) cards
	* @param cards array of 2 containing what cards to set
	*/
	void setLocalPlayerCards(const std::array<Card, 2>& cards)
	{
		playerSlots.at(nickSlotMap.at(ourNickname)).setRealCards(cards);
		refreshHighlight();
	}

	/**
	* @brief Method that makes players who were taking part in a showdown to show their cards
	* @param result result of the showdown
	*/
	void showPlayersCardsForShowdown(const ShowdownResult& result);

	/**
	* @brief Method that draws text using ImGui
	* @param layout offsets and sizes of the layout, used for drawing
	* @param willShowSpectatorMode if true gui will show spectator mode
	*/
	void drawText(const ViewportLayout& layout, bool willShowSpectatorMode) const;

	/**
	* @brief Method that finds player from nick and calls PlayerSlot::setLastAction() to set his last action, and if there is a raise clears every other player's last action
	* @details It skips if playerNick is local player's
	* @param playerNick player's nickname that we want to change last action
	* @param playerAction action of the player
	*/
	void setPlayerLastAction(const std::string& playerNick, const PlayerAction& playerAction);

	/**
	* @brief Method that gets if local player is out
	* @return true if local player is out of the game
	*/
	bool getIsLocalPlayerOut() const
	{
		return playerSlots[nickSlotMap.at(ourNickname)].getIsOutOfGame();
	}

	/**
	* @brief Method that draws results of the showdown on the screen where hud is placed
	* @param layout offsets and sizes of the layout, used for drawing
	*/
	void drawShowdownResult(const ViewportLayout& layout) const;
};