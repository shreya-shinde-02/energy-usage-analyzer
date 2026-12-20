#include <gtest/gtest.h>

extern "C" {
#include "validation.h"
}

TEST(ValidateReadings, ValidReadingsReturnOk)
{
    EXPECT_EQ(OK, validateMeterReadings(100, 250));
}

TEST(ValidateReadings, CurrentLessThanPreviousIsInvalid)
{
    EXPECT_EQ(ERR_INVALID_INPUT, validateMeterReadings(500, 499));
}

TEST(ValidateReadings, NegativeReadingIsInvalid)
{
    EXPECT_EQ(ERR_INVALID_INPUT, validateMeterReadings(-1, 100));
}

TEST(ValidateReadings, EqualReadingsAreValidBoundary)
{
    EXPECT_EQ(OK, validateMeterReadings(300, 300));
}

TEST(ValidateMeterId, EmptyIdIsInvalid)
{
    EXPECT_EQ(0, isValidMeterId(""));
}
