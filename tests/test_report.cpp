#include <gtest/gtest.h>

extern "C" {
#include "report.h"
}

TEST(CalculateCost, ZeroUnitsCostsNothing)
{
    EXPECT_NEAR(0.0, calculateCost(0), 0.001);
}

TEST(CalculateCost, ExactSecondTierBoundary)
{
    /* 100 * 5 + 200 * 7 = 1900 */
    EXPECT_NEAR(1900.0, calculateCost(300), 0.001);
}

TEST(CalculateCost, ExactThirdTierBoundary)
{
    /* 1900 + 200 * 10 = 3900 */
    EXPECT_NEAR(3900.0, calculateCost(500), 0.001);
}

TEST(CalculateCost, NegativeUnitsReturnsMinusOne)
{
    EXPECT_NEAR(-1.0, calculateCost(-5), 0.001);
}

TEST(DetermineStatus, LowNormalBoundary)
{
    EXPECT_EQ(STATUS_LOW, determineUsageStatus(99));
    EXPECT_EQ(STATUS_NORMAL, determineUsageStatus(100));
}

TEST(DetermineStatus, NormalHighBoundary)
{
    EXPECT_EQ(STATUS_NORMAL, determineUsageStatus(300));
    EXPECT_EQ(STATUS_HIGH, determineUsageStatus(301));
}

TEST(DetermineStatus, HighCriticalBoundary)
{
    EXPECT_EQ(STATUS_HIGH, determineUsageStatus(500));
    EXPECT_EQ(STATUS_CRITICAL, determineUsageStatus(501));
}
