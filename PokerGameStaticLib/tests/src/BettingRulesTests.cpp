#include <gtest/gtest.h>
#include "manager/BettingRules.h"
#include "manager/TableState.h"
#include "player/PlayerState.h"
#include <algorithm>

namespace {
	bool hasAction(const BettingRules::AvailableOptions& options, ActionType actionType)
	{
		auto it{ std::find(options.actions.begin(), options.actions.end(), actionType) };
		return it != options.actions.end();
	}
}


TEST(BettingRules, NormalSituationWithCheck)
{

	TableState tableState{
	.amountToCall = 0,
	.currentHighestBet = 20,
	.currentPot = 60,
	.lastFullRaiseAmount = 20,
	.playersInRound = 3,
	};

	PlayerState playerState{
		.currentChips = 980,
		.currentBet = 20,
	};


	auto options{ BettingRules::getPossibleOptions(tableState, playerState) };
	
	EXPECT_FALSE(hasAction(options, ActionType::CALL));
	EXPECT_TRUE(hasAction(options, ActionType::CHECK));
	EXPECT_TRUE(hasAction(options, ActionType::FOLD));
	EXPECT_TRUE(hasAction(options, ActionType::RAISE));

	EXPECT_EQ(options.minRaiseTo, 40);	// 20 + 20	
	EXPECT_EQ(options.maxRaiseTo,  1000); // 980 + 20
}

TEST(BettingRules, NormalSituationWithCall)
{

	TableState tableState{
	.amountToCall = 20,
	.currentHighestBet = 20,
	.currentPot = 30,
	.lastFullRaiseAmount = 20,
	.playersInRound = 3,
	};

	PlayerState playerState{
		.currentChips = 1000,
		.currentBet = 0,
	};


	auto options{ BettingRules::getPossibleOptions(tableState, playerState) };

	EXPECT_TRUE(hasAction(options, ActionType::CALL));
	EXPECT_FALSE(hasAction(options, ActionType::CHECK));
	EXPECT_TRUE(hasAction(options, ActionType::FOLD));
	EXPECT_TRUE(hasAction(options, ActionType::RAISE));

	EXPECT_EQ(options.minRaiseTo, 40);	// 20 + 20	
	EXPECT_EQ(options.maxRaiseTo, 1000); // 1000 + 0
}

TEST(BettingRules, ZeroChipsReturnsNONE)
{

	TableState tableState{
	.amountToCall = 30,
	.currentHighestBet = 530,
	.currentPot = 1560,
	.lastFullRaiseAmount = 20,
	.playersInRound = 3,
	};

	PlayerState playerState{
		.currentChips = 0,
		.currentBet = 500,
	};


	auto options{ BettingRules::getPossibleOptions(tableState, playerState) };

	EXPECT_FALSE(hasAction(options, ActionType::CALL));
	EXPECT_FALSE(hasAction(options, ActionType::CHECK));
	EXPECT_FALSE(hasAction(options, ActionType::FOLD));
	EXPECT_FALSE(hasAction(options, ActionType::RAISE));

	EXPECT_EQ(options.minRaiseTo, options.maxRaiseTo);
	EXPECT_EQ(options.minRaiseTo, 0);

	EXPECT_TRUE(hasAction(options, ActionType::NONE));
}

TEST(BettingRules, ShouldntBeAbleToRaise)
{

	TableState tableState{
	.amountToCall = 400,
	.currentHighestBet = 500,
	.currentPot = 620,
	.lastFullRaiseAmount = 480,
	.playersInRound = 3,
	};

	PlayerState playerState{
		.currentChips = 300,
		.currentBet = 100,
	};


	auto options{ BettingRules::getPossibleOptions(tableState, playerState) };

	EXPECT_TRUE(hasAction(options, ActionType::CALL));
	EXPECT_FALSE(hasAction(options, ActionType::CHECK));
	EXPECT_TRUE(hasAction(options, ActionType::FOLD));
	EXPECT_FALSE(hasAction(options, ActionType::RAISE));

}

TEST(BettingRules, CurrentChipsEqualAmountToCall)
{

	TableState tableState{
	.amountToCall = 600,
	.currentHighestBet = 1000,
	.currentPot = 1800,
	.lastFullRaiseAmount = 480,
	.playersInRound = 3,
	};

	PlayerState playerState{
		.currentChips = 600,
		.currentBet = 400,
	};


	auto options{ BettingRules::getPossibleOptions(tableState, playerState) };

	EXPECT_TRUE(hasAction(options, ActionType::CALL));
	EXPECT_FALSE(hasAction(options, ActionType::CHECK));
	EXPECT_TRUE(hasAction(options, ActionType::FOLD));
	EXPECT_FALSE(hasAction(options, ActionType::RAISE));

}

TEST(BettingRules, NotFullRaise)
{

	TableState tableState{
	.amountToCall = 1300,
	.currentHighestBet = 5800,
	.currentPot = 10300,
	.lastFullRaiseAmount = 800,
	.playersInRound = 3,
	};

	PlayerState playerState{
		.currentChips = 2000,
		.currentBet = 4500,
	};


	auto options{ BettingRules::getPossibleOptions(tableState, playerState) };

	EXPECT_TRUE(hasAction(options, ActionType::CALL));
	EXPECT_FALSE(hasAction(options, ActionType::CHECK));
	EXPECT_TRUE(hasAction(options, ActionType::FOLD));
	EXPECT_TRUE(hasAction(options, ActionType::RAISE));

	EXPECT_EQ(options.minRaiseTo, options.maxRaiseTo);
	EXPECT_EQ(options.minRaiseTo, 6500);
}

TEST(BettingRules, PlayerChipsEqualMinRaise)
{

	TableState tableState{
	.amountToCall = 600,
	.currentHighestBet = 2000,
	.currentPot = 3400,
	.lastFullRaiseAmount = 800,
	.playersInRound = 3,
	};

	PlayerState playerState{
		.currentChips = 1400,
		.currentBet = 1400,
	};


	auto options{ BettingRules::getPossibleOptions(tableState, playerState) };

	EXPECT_TRUE(hasAction(options, ActionType::CALL));
	EXPECT_FALSE(hasAction(options, ActionType::CHECK));
	EXPECT_TRUE(hasAction(options, ActionType::FOLD));
	EXPECT_TRUE(hasAction(options, ActionType::RAISE));

	EXPECT_EQ(options.minRaiseTo, options.maxRaiseTo);
	EXPECT_EQ(options.minRaiseTo, 2800);
}


TEST(BettingRules, NONEReturnsFalse)
{
	BettingRules::AvailableOptions optionsWithNONEOnly{ .actions = {ActionType::NONE} };
	PlayerAction playerAction{ .actionType = ActionType::NONE };
	
	BettingRules::AvailableOptions randomOptions{ .actions = {ActionType::FOLD, ActionType::CALL} };

	EXPECT_FALSE(BettingRules::isActionValid(optionsWithNONEOnly, playerAction));
	EXPECT_FALSE(BettingRules::isActionValid(randomOptions, playerAction));
}

TEST(BettingRules, ActionNotInListReturnsFalse)
{
	BettingRules::AvailableOptions optionsWithRaise{ .actions = {ActionType::FOLD, ActionType::CALL}, .minRaiseTo = 100, .maxRaiseTo = 5000 };
	PlayerAction playerAction{ .actionType = ActionType::RAISE, .amount = 1000 };

	EXPECT_FALSE(BettingRules::isActionValid(optionsWithRaise, playerAction));
}

TEST(BettingRules, RaiseUnderMinReturnsFalse)
{
	BettingRules::AvailableOptions optionsWithRaise{ .actions = {ActionType::FOLD, ActionType::CALL, ActionType::RAISE}, .minRaiseTo = 100, .maxRaiseTo = 1000 };
	PlayerAction playerAction{ .actionType = ActionType::RAISE, .amount = 10 };

	EXPECT_FALSE(BettingRules::isActionValid(optionsWithRaise, playerAction));
}

TEST(BettingRules, RaiseOverMaxReturnsFalse)
{
	BettingRules::AvailableOptions optionsWithRaise{ .actions = {ActionType::FOLD, ActionType::CALL, ActionType::RAISE}, .minRaiseTo = 100, .maxRaiseTo = 1000 };
	PlayerAction playerAction{ .actionType = ActionType::RAISE, .amount = 2000 };

	EXPECT_FALSE(BettingRules::isActionValid(optionsWithRaise, playerAction));
}

TEST(BettingRules, RaiseEqualMaxReturnsTrue)
{
	BettingRules::AvailableOptions optionsWithRaise{ .actions = {ActionType::FOLD, ActionType::CALL, ActionType::RAISE}, .minRaiseTo = 100, .maxRaiseTo = 1000 };
	PlayerAction playerAction{ .actionType = ActionType::RAISE, .amount = 1000 };

	EXPECT_TRUE(BettingRules::isActionValid(optionsWithRaise, playerAction));
}

TEST(BettingRules, RaiseEqualMinReturnsTrue)
{
	BettingRules::AvailableOptions optionsWithRaise{ .actions = {ActionType::FOLD, ActionType::CALL, ActionType::RAISE}, .minRaiseTo = 100, .maxRaiseTo = 1000 };
	PlayerAction playerAction{ .actionType = ActionType::RAISE, .amount = 100 };

	EXPECT_TRUE(BettingRules::isActionValid(optionsWithRaise, playerAction));
}

TEST(BettingRules, CorrectActionWithoutAmountReturnsTrue)
{
	BettingRules::AvailableOptions optionsWithCall{ .actions = {ActionType::FOLD, ActionType::CALL, ActionType::RAISE}, .minRaiseTo = 100, .maxRaiseTo = 1000 };
	BettingRules::AvailableOptions optionsWithCheck{ .actions = {ActionType::FOLD, ActionType::CHECK, ActionType::RAISE}, .minRaiseTo = 100, .maxRaiseTo = 1000 };

	PlayerAction callAction{ .actionType = ActionType::CALL, .amount = 0 };
	PlayerAction checkAction{ .actionType = ActionType::CHECK, .amount = 0 };
	PlayerAction foldAction{ .actionType = ActionType::FOLD, .amount = 0 };

	EXPECT_TRUE(BettingRules::isActionValid(optionsWithCall, callAction));
	EXPECT_TRUE(BettingRules::isActionValid(optionsWithCheck, checkAction));
	EXPECT_TRUE(BettingRules::isActionValid(optionsWithCheck, foldAction));
}