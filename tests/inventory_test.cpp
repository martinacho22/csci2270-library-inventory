#include "inventory.h"
#include <gtest/gtest.h>

using library::Book;
using library::Inventory;
using library::LoanResult;

namespace {
const Book sample{1, "River Guide", "Sam Reed", 2020, true};
}

TEST(InventoryAdd, StartsEmpty) {
    EXPECT_EQ(Inventory{}.size(), 0U);
}

TEST(InventoryAdd, AcceptsValidBook) {
    Inventory books;
    EXPECT_TRUE(books.add(sample));
}

TEST(InventoryAdd, IncrementsSize) {
    Inventory books;
    books.add(sample);
    EXPECT_EQ(books.size(), 1U);
}

TEST(InventoryAdd, RejectsDuplicateId) {
    Inventory books;
    books.add(sample);
    EXPECT_FALSE(books.add(sample));
}

TEST(InventoryAdd, DuplicateDoesNotIncreaseSize) {
    Inventory books;
    books.add(sample);
    books.add(sample);
    EXPECT_EQ(books.size(), 1U);
}

TEST(InventoryAdd, RejectsInvalidBook) {
    Inventory books;
    EXPECT_FALSE(books.add({0, "River Guide", "Sam Reed", 2020, true}));
}
