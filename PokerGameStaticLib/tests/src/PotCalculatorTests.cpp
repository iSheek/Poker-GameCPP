#include <gtest/gtest.h>
#include "manager/PotCalculator.h"
#include <algorithm>
#include <vector>

namespace
{
	int potsSum(const std::vector <PotCalculator::Pot>& allPots)
	{
		int sum{ 0 };
		for (const auto& pot : allPots)
		{
			sum += pot.totalChips;
		}
		return sum;
	}
}


TEST(PotCalculator, ShouldBeOnePot)
{
	std::vector<PublicPlayerInfo> playerInfos{
		PublicPlayerInfo {
			.name = "APLAYER",
			.chips = 5000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "BPLAYER",
			.chips = 3000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "CPLAYER",
			.chips = 2000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		}
	};

	auto pots{ PotCalculator::getAllPots(playerInfos) };

	EXPECT_EQ(potsSum(pots), 9000);
	ASSERT_EQ(pots.size(), 1);
	EXPECT_EQ(pots[0].authorizedPlayersIndices.size(), 3);
}

TEST(PotCalculator, FoldedShouldNotBeAuthorized)
{
	std::vector<PublicPlayerInfo> playerInfos{
		PublicPlayerInfo {
			.name = "APLAYER",
			.chips = 5000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "BPLAYER",
			.chips = 3000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "CPLAYER",
			.chips = 2000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = true,
		}
	};

	auto pots{ PotCalculator::getAllPots(playerInfos) };

	EXPECT_EQ(potsSum(pots), 9000);
	ASSERT_EQ(pots.size(), 1);
	EXPECT_EQ(pots[0].authorizedPlayersIndices, (std::vector<int>{0, 1}));
}

TEST(PotCalculator, ShouldBeTwoPots)
{
	std::vector<PublicPlayerInfo> playerInfos{
		PublicPlayerInfo {
			.name = "APLAYER",
			.chips = 5000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "BPLAYER",
			.chips = 0,
			.currentBet = 0,
			.totalBet = 2000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "CPLAYER",
			.chips = 2000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		}
	};

	auto pots{ PotCalculator::getAllPots(playerInfos) };

	EXPECT_EQ(potsSum(pots), 8000);
	ASSERT_EQ(pots.size(), 2);
	EXPECT_EQ(pots[1].authorizedPlayersIndices, (std::vector<int>{0, 2}));
	EXPECT_EQ(pots[1].totalChips, 2000);
	EXPECT_EQ(pots[0].authorizedPlayersIndices, (std::vector<int>{0, 1, 2}));
}


TEST(PotCalculator, ShouldBeThreePots)
{
	std::vector<PublicPlayerInfo> playerInfos{
		PublicPlayerInfo {
			.name = "APLAYER",
			.chips = 0,
			.currentBet = 0,
			.totalBet = 1000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "BPLAYER",
			.chips = 0,
			.currentBet = 0,
			.totalBet = 2000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "CPLAYER",
			.chips = 2000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "DPLAYER",
			.chips = 2000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		}
	};

	auto pots{ PotCalculator::getAllPots(playerInfos) };

	EXPECT_EQ(potsSum(pots), 9000);
	ASSERT_EQ(pots.size(), 3);
	EXPECT_EQ(pots[2].authorizedPlayersIndices, (std::vector<int>{2,3}));
	EXPECT_EQ(pots[2].totalChips, 2000);
	EXPECT_EQ(pots[1].authorizedPlayersIndices, (std::vector<int>{1, 2, 3}));
	EXPECT_EQ(pots[1].totalChips, 3000);
	EXPECT_EQ(pots[0].authorizedPlayersIndices, (std::vector<int>{0, 1, 2, 3}));
}

TEST(PotCalculator, OneNotFolded)
{
	std::vector<PublicPlayerInfo> playerInfos{
		PublicPlayerInfo {
			.name = "APLAYER",
			.chips = 0,
			.currentBet = 0,
			.totalBet = 1000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "BPLAYER",
			.chips = 0,
			.currentBet = 0,
			.totalBet = 2000,
			.hasFolded = true,
		},
		PublicPlayerInfo {
			.name = "CPLAYER",
			.chips = 2000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = true,
		},
		PublicPlayerInfo {
			.name = "DPLAYER",
			.chips = 2000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = true,
		}
	};

	auto pots{ PotCalculator::getAllPots(playerInfos) };

	EXPECT_EQ(potsSum(pots), 9000);
	ASSERT_EQ(pots.size(), 1);
	EXPECT_EQ(pots[0].authorizedPlayersIndices, (std::vector<int>{0}));
}

TEST(PotCalculator, EmptyVectorShouldThrow)
{
	std::vector<PublicPlayerInfo> playerInfos{};
	EXPECT_THROW(PotCalculator::getAllPots(playerInfos), std::runtime_error);
}


TEST(PotCalculator, AllInLowerThanHighest)
{
	std::vector<PublicPlayerInfo> playerInfos{
		PublicPlayerInfo {
			.name = "APLAYER",
			.chips = 0,
			.currentBet = 0,
			.totalBet = 1000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "BPLAYER",
			.chips = 0,
			.currentBet = 0,
			.totalBet = 1000,
			.hasFolded = false,
		},
		PublicPlayerInfo {
			.name = "CPLAYER",
			.chips = 2000,
			.currentBet = 0,
			.totalBet = 3000,
			.hasFolded = false,
		}
	};

	auto pots{ PotCalculator::getAllPots(playerInfos) };

	EXPECT_EQ(potsSum(pots), 5000);
	ASSERT_EQ(pots.size(), 2);
	EXPECT_EQ(pots[0].authorizedPlayersIndices, (std::vector<int>{0,1,2}));
	EXPECT_EQ(pots[0].totalChips, 3000);
	EXPECT_EQ(pots[1].authorizedPlayersIndices, (std::vector<int>{2}));
}