#include "number.h"
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

TEST(PositiveInteger, AcceptsPositiveValue) {
    EXPECT_EQ(library::positiveInteger("42"), 42);
}

TEST(PositiveInteger, AcceptsMaximumInt) {
    const int largest = std::numeric_limits<int>::max();
    EXPECT_EQ(library::positiveInteger(std::to_string(largest)), largest);
}

class InvalidNumber : public testing::TestWithParam<const char*> {};

TEST_P(InvalidNumber, RejectsInvalidToken) {
    EXPECT_THROW(library::positiveInteger(GetParam()), std::runtime_error);
}

INSTANTIATE_TEST_SUITE_P(StrictInput, InvalidNumber,
    testing::Values("", "0", "-1", "+2", "12abc", "1.5", " 2", "2 ",
                    "999999999999999999999999"));
