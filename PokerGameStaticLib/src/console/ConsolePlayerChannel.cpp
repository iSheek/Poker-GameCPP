/**
 * @file ConsolePlayerChannel.cpp
 * @brief File containing definition of ConsolePlayerChannel's methods
 */

#include "manager/BettingRules.h"
#include "console/ConsolePlayerChannel.h"
#include "cards/CardFormatter.h"
#include "console/ConsoleUtils.h"
#include "console/ConsoleConstants.h"
#include "hand/HandScore.h"
#include <iostream>
#include <limits>
#include <Windows.h>
#include <filesystem>
#include <string>
#include <string_view>


constexpr auto LOGFILE_NAME = "playersmoveinfo.log";

int ConsolePlayerChannel::askForValueToRaise(const TableState& tableState, const PlayerState& playerState, int xPlacement, int yPlacement)
{
	int valueToRaise = 0;

	bool validRaise = false;

	while (!validRaise) {
		ConsoleUtils::printAt(xPlacement, yPlacement++, "HOW MUCH (0 to go back): ");
		while (!(std::cin >> valueToRaise))
		{
			ConsoleUtils::printAt(xPlacement, yPlacement++, "BAD VALUE!");
			std::cin.clear();
			std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
		}
		if (valueToRaise == 0) return 0;
        auto options{ BettingRules::getPossibleOptions(tableState, playerState) };
        if (!BettingRules::isActionValid(options, PlayerAction{ .actionType = ActionType::RAISE, .amount = valueToRaise }))
		{
			ConsoleUtils::printAt(xPlacement, yPlacement++, "Invalid value!");
		}
        else
        {
            validRaise = true;
        }
	}
	return valueToRaise;
}

PlayerAction ConsolePlayerChannel::requestAction(const TableState& tableState, const PlayerState& playerState)
{


	int xForPlayerCards = (MAX_LINE_LENGTH - ((CARD_WIDTH * 4 / 3) * MAX_PLAYERS_CARDS)) / 4;
	int yForPlayerCards = STARTING_Y_FOR_PLAYER_CARDS;


	for (const auto& card : playerState.playersCards)
	{
		auto cardGraphic = ConsoleUtils::generateCardGraphic(card);
		for (const auto& graphicLine : cardGraphic)
		{
			ConsoleUtils::printAt(xForPlayerCards, yForPlayerCards++, graphicLine);

		}
		xForPlayerCards += (CARD_WIDTH * 4 / 3);
		yForPlayerCards = STARTING_Y_FOR_PLAYER_CARDS;
	}


	int yForAction = STARTING_Y_FOR_COMMUNITY_CARDS + CARD_LENGTH + 4;

	PlayerAction playerAction = { ActionType::NONE, 0 };

	int userInput = 1;

	bool askForInputs = true;

	while (askForInputs)
	{
		// reset variable after every loop
		int yForAction = STARTING_Y_FOR_COMMUNITY_CARDS + CARD_LENGTH + 4;

		ConsoleUtils::printAt(xForPlayerCards, yForAction++, "YOUR CHIPS: " + std::to_string(playerState.currentChips));


		std::string callOrCheckText = "1. ";

		if (tableState.amountToCall == 0) callOrCheckText += "CHECK";
		else if (tableState.amountToCall >= playerState.currentChips) callOrCheckText += "CALL (ALL-IN)";
		else callOrCheckText += "CALL";

		ConsoleUtils::printAt(xForPlayerCards, yForAction++, "===MAKE YOUR DECISION===");
		ConsoleUtils::printAt(xForPlayerCards, yForAction++, callOrCheckText);
		ConsoleUtils::printAt(xForPlayerCards, yForAction++, "2. FOLD");
		ConsoleUtils::printAt(xForPlayerCards, yForAction++, "3. RAISE");

		ConsoleUtils::printAt(xForPlayerCards, yForAction++, "YOUR CHOICE: ");
		while (!(std::cin >> userInput))
		{
			ConsoleUtils::printAt(xForPlayerCards, yForAction++, "BAD VALUE!");
			std::cin.clear();
			std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
		}


		if (tableState.amountToCall == 0)
		{
			switch (userInput)
			{
			case 1:
				playerAction.actionType = ActionType::CHECK;
				askForInputs = false;
				break;
			case 2:
				playerAction.actionType = ActionType::FOLD;
				askForInputs = false;
				break;
			case 3:
				playerAction.actionType = ActionType::RAISE;
				playerAction.amount = askForValueToRaise(tableState, playerState, xForPlayerCards, yForAction++);
				if (playerAction.amount != 0) askForInputs = false;
				else
				{
					ConsoleUtils::printAt(xForPlayerCards, yForAction++, "--RAISE CANCELED--");
				}
				break;
			default:
				ConsoleUtils::printAt(xForPlayerCards, yForAction++, "WRONG CHOICE!");
				break;
			}
		}
		else
		{
			switch (userInput)
			{
			case 1:
				playerAction.actionType = ActionType::CALL;
				askForInputs = false;
				break;
			case 2:
				playerAction.actionType = ActionType::FOLD;
				askForInputs = false;
				break;
			case 3:
				playerAction.actionType = ActionType::RAISE;
				playerAction.amount = askForValueToRaise(tableState, playerState, xForPlayerCards, yForAction++);
				if (playerAction.amount != 0) askForInputs = false;
				else ConsoleUtils::printAt(xForPlayerCards, yForAction++, "--RAISE CANCELED--");
				break;
			default:
				ConsoleUtils::printAt(xForPlayerCards, yForAction++, "WRONG CHOICE!");
				break;
			}
		}
	}
	return playerAction;
}


ConsolePlayerChannel::ConsolePlayerChannel()
{
    // unlock ANSI sequences in windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

    std::filesystem::path logDir = std::filesystem::current_path() / "logs";

    std::filesystem::create_directories(logDir);

    std::filesystem::path logPath = logDir / LOGFILE_NAME;

    this->logFile.open(logPath);
    if (!logFile.is_open())
    {
        throw std::runtime_error("ERROR FILE WASN'T OPENED");
    }
    // sequence turning off line wrapping
    std::cout << "\033[?7l";

}

ConsolePlayerChannel::~ConsolePlayerChannel()
{
    this->logFile.close();

    // allow line wrapping again
    std::cout << "\033[?7h";
}


void ConsolePlayerChannel::addLog(std::string_view message)
{
    if (!logFile.is_open()) return;

    logFile << message << '\n';
    logFile.flush();

    this->uiLogs.push_back(static_cast<std::string>(message));
    if (uiLogs.size() > MAX_LOGS_IN_CONSOLE)
    {
        uiLogs.erase(uiLogs.begin());
    }

}

void ConsolePlayerChannel::renderTable(const TableState& tableState, const std::vector<PublicPlayerInfo>& publicPlayersInfo)
{

    system("cls");

    int startingXForPlayerInfo = MAX_LINE_LENGTH / static_cast<int>((publicPlayersInfo.size()));

    int maxTextForName = startingXForPlayerInfo - 2;

    int xForPlayerInfo = startingXForPlayerInfo;


    for (const auto& playerInfo : publicPlayersInfo)
    {
        std::string name = playerInfo.name;
        if (name.length() > maxTextForName && maxTextForName > 0)
        {
            name = name.substr(0, maxTextForName);
        }

        ConsoleUtils::printAt(xForPlayerInfo, Y_FOR_PLAYERS_INFO, name);

        std::string currentChips = "CHIPS: " + std::to_string(playerInfo.chips);
        ConsoleUtils::printAt(xForPlayerInfo, Y_FOR_PLAYERS_INFO + 1, currentChips);

        std::string currentBet = "CURRENT BET: " + std::to_string(playerInfo.currentBet);
        ConsoleUtils::printAt(xForPlayerInfo, Y_FOR_PLAYERS_INFO + 2, currentBet);

        std::string totalBet = "TOTAL BET: " + std::to_string(playerInfo.totalBet);
        ConsoleUtils::printAt(xForPlayerInfo, Y_FOR_PLAYERS_INFO + 3, totalBet);

        if (playerInfo.hasFolded)
        {
            ConsoleUtils::printAt(xForPlayerInfo, Y_FOR_PLAYERS_INFO + 4, "FOLDED");
        }

        xForPlayerInfo += startingXForPlayerInfo;

    }



    int xForCommunityCards = (MAX_LINE_LENGTH - ((CARD_WIDTH * 4 / 3) * MAX_COMMUNITY_CARDS)) / 2;
    int yForCommunityCards = STARTING_Y_FOR_COMMUNITY_CARDS;

    for (const auto& card : tableState.communityCards)
    {
        auto cardGraphic = ConsoleUtils::generateCardGraphic(card);
        for (const auto& graphicLine : cardGraphic)
        {
            ConsoleUtils::printAt(xForCommunityCards, yForCommunityCards++, graphicLine);

        }
        xForCommunityCards += (CARD_WIDTH * 4 / 3);
        yForCommunityCards = STARTING_Y_FOR_COMMUNITY_CARDS;
    }






    int xForInfo = STARTING_X_FOR_LOGS, yForInfo = STARTING_Y_FOR_LOGS;

    ConsoleUtils::printAt(xForInfo, yForInfo++, "====================================");
    ConsoleUtils::printAt(xForInfo, yForInfo++, "MAIN POT: " + std::to_string(tableState.currentPot));
    ConsoleUtils::printAt(xForInfo, yForInfo++, "HIGHEST BET: " + std::to_string(tableState.currentHighestBet));

    ConsoleUtils::printAt(xForInfo, yForInfo++, "====================================");

    ConsoleUtils::printAt(xForInfo, yForInfo++, "==== LOGS ====");
    for (const auto& log : uiLogs)
    {
        ConsoleUtils::printAt(xForInfo, yForInfo++, log);
    }

}

std::string ConsolePlayerChannel::actionToString(PlayerAction action)
{
    std::string toReturn = ": ";

    switch (action.actionType)
    {
    case ActionType::FOLD:
        toReturn += "FOLD";
        break;
    case ActionType::CALL:
        toReturn += "CALL";
        break;
    case ActionType::CHECK:
        toReturn += "CHECK";
        break;
    case ActionType::RAISE:
        toReturn += ("RAISE TO " + std::to_string(action.amount));
        break;
    default:
        toReturn += "???";
        break;
    }

    return toReturn;

}


void ConsolePlayerChannel::onPlayerAction(const std::string& playerName, const PlayerAction& action)
{

    this->addLog(playerName + actionToString(action));
}


void ConsolePlayerChannel::onShowdown(const ShowdownResult& showdownResult)
{

    for (const auto& pw : showdownResult.potWinners)
    {
        if (!pw.handsWereEvaluated)
        {
            this->addLog("There was no showdown");
            continue;
        }
        std::string winnerLog = "SHOWDOWN FOR ";
        winnerLog += std::to_string(pw.potAmount);
        winnerLog += " WON BY: ";
        for (auto& w : pw.winnersNames)
        {
            winnerLog += w + " ";
        }
        
        std::string firstWinnerName{};
        if (pw.winnersNames.size() > 0)
        {
            firstWinnerName = pw.winnersNames[0];
        }

        HandScore firstWinnerHandScore{};

        for (const auto& ph : showdownResult.playersHands)
        {
            firstWinnerHandScore = ph.name == firstWinnerName ? ph.hand : firstWinnerHandScore;
        }
        winnerLog += "WITH: " + CardFormatter::getHandName(firstWinnerHandScore.hand);
        this->addLog(winnerLog);
    }

}
