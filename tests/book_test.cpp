#include "book.h"
#include <gtest/gtest.h>

using library::Book;
using library::validBook;

TEST(BookValidation, AcceptsValidRecord) {
    EXPECT_TRUE(validBook({1, "River Guide", "Sam Reed", 2020, true}));
}

TEST(BookValidation, RejectsZeroId) {
    EXPECT_FALSE(validBook({0, "River Guide", "Sam Reed", 2020, true}));
}

TEST(BookValidation, RejectsNegativeId) {
    EXPECT_FALSE(validBook({-1, "River Guide", "Sam Reed", 2020, true}));
}

TEST(BookValidation, RejectsBlankTitle) {
    EXPECT_FALSE(validBook({1, "   ", "Sam Reed", 2020, true}));
}

TEST(BookValidation, RejectsEmptyAuthor) {
    EXPECT_FALSE(validBook({1, "River Guide", "", 2020, true}));
}

TEST(BookValidation, RejectsControlCharacters) {
    EXPECT_FALSE(validBook({1, "River\nGuide", "Sam Reed", 2020, true}));
}

TEST(BookValidation, RejectsYearZero) {
    EXPECT_FALSE(validBook({1, "River Guide", "Sam Reed", 0, true}));
}

TEST(BookValidation, RejectsYearAboveRange) {
    EXPECT_FALSE(validBook({1, "River Guide", "Sam Reed", 10000, true}));
}

TEST(BookValidation, AcceptsYearBoundaries) {
    EXPECT_TRUE(validBook({1, "River Guide", "Sam Reed", 1, true}));
    EXPECT_TRUE(validBook({1, "River Guide", "Sam Reed", 9999, true}));
}
