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

TEST(InventoryFind, ReturnsMatchingBook) {
    Inventory books;
    books.add(sample);
    ASSERT_TRUE(books.find(1));
    EXPECT_EQ(books.find(1)->title, "River Guide");
}

TEST(InventoryFind, ReportsMissingId) {
    EXPECT_FALSE(Inventory{}.find(999));
}

TEST(InventoryCount, EmptyLibraryHasNoAvailableBooks) {
    EXPECT_EQ(Inventory{}.availableCount(), 0U);
}

TEST(InventoryCount, ExcludesCheckedOutBooks) {
    Inventory books;
    books.add(sample);
    books.add({2, "Second", "Author", 2020, false});
    EXPECT_EQ(books.availableCount(), 1U);
}

TEST(InventoryCount, ReflectsCheckout) {
    Inventory books;
    books.add(sample);
    books.checkOut(1);
    EXPECT_EQ(books.availableCount(), 0U);
}

TEST(InventoryCount, ReflectsReturn) {
    Inventory books;
    books.add({2, "Second", "Author", 2020, false});
    books.returnBook(2);
    EXPECT_EQ(books.availableCount(), 1U);
}

TEST(InventoryList, HandlesEmptyLibrary) {
    EXPECT_TRUE(Inventory{}.list().empty());
}

TEST(InventoryList, SortsIdsRegardlessOfInsertionOrder) {
    Inventory books;
    books.add({8, "Eight", "Author", 2020, true});
    books.add(sample);
    books.add({3, "Three", "Author", 2020, true});
    const auto rows = books.list();
    ASSERT_EQ(rows.size(), 3U);
    EXPECT_EQ((std::vector<int>{rows[0].id, rows[1].id, rows[2].id}),
              (std::vector<int>{1, 3, 8}));
}

TEST(InventoryRemove, ReportsExistingBookRemoved) {
    Inventory books;
    books.add(sample);
    EXPECT_TRUE(books.remove(1));
}

TEST(InventoryRemove, RemovedBookCannotBeFound) {
    Inventory books;
    books.add(sample);
    books.remove(1);
    EXPECT_FALSE(books.find(1));
}

TEST(InventoryRemove, ReportsMissingBook) {
    Inventory books;
    EXPECT_FALSE(books.remove(999));
}

TEST(InventoryRemove, AllowsReusingDeletedId) {
    Inventory books;
    books.add(sample);
    books.remove(1);
    EXPECT_TRUE(books.add(sample));
}

TEST(InventoryCheckout, SucceedsForAvailableBook) {
    Inventory books;
    books.add(sample);
    EXPECT_EQ(books.checkOut(1), LoanResult::Success);
}

TEST(InventoryCheckout, MarksBookUnavailable) {
    Inventory books;
    books.add(sample);
    books.checkOut(1);
    EXPECT_FALSE(books.find(1)->available);
}

TEST(InventoryCheckout, RejectsRepeatedCheckout) {
    Inventory books;
    books.add(sample);
    books.checkOut(1);
    EXPECT_EQ(books.checkOut(1), LoanResult::AlreadyCheckedOut);
}

TEST(InventoryCheckout, ReportsMissingId) {
    Inventory books;
    EXPECT_EQ(books.checkOut(999), LoanResult::NotFound);
}

TEST(InventoryReturn, SucceedsForCheckedOutBook) {
    Inventory books;
    books.add(sample);
    books.checkOut(1);
    EXPECT_EQ(books.returnBook(1), LoanResult::Success);
}

TEST(InventoryReturn, MakesBookAvailableAgain) {
    Inventory books;
    books.add(sample);
    books.checkOut(1);
    books.returnBook(1);
    EXPECT_TRUE(books.find(1)->available);
}

TEST(InventoryReturn, RejectsReturnOfAvailableBook) {
    Inventory books;
    books.add(sample);
    EXPECT_EQ(books.returnBook(1), LoanResult::AlreadyAvailable);
}

TEST(InventoryReturn, ReportsMissingId) {
    Inventory books;
    EXPECT_EQ(books.returnBook(999), LoanResult::NotFound);
}

TEST(InventoryFind, DuplicateKeepsOriginalTitle) {
    Inventory books;
    books.add(sample);
    books.add({1, "Replacement", "Someone Else", 2000, false});
    EXPECT_EQ(books.find(1)->title, "River Guide");
}

TEST(InventoryFind, ReturnedCopyCannotMutateStoredBook) {
    Inventory books;
    books.add(sample);
    auto copy = books.find(1);
    copy->title = "Changed";
    EXPECT_EQ(books.find(1)->title, "River Guide");
}
