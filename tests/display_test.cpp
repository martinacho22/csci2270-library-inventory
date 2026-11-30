#include "display.h"
#include <gtest/gtest.h>
#include <sstream>

using namespace library;

TEST(DisplayBook, ShowsAllFieldsAndAvailability) {
    std::ostringstream output;
    printBook({1, "One", "Author", 2020, true}, output);
    EXPECT_EQ(output.str(), "1 | One | Author | 2020 | Available\n");
}

TEST(DisplayBook, DistinguishesCheckedOutBooks) {
    std::ostringstream output;
    printBook({1, "One", "Author", 2020, false}, output);
    EXPECT_NE(output.str().find("Checked out"), std::string::npos);
}

TEST(DisplayList, ExplainsEmptyLibrary) {
    std::ostringstream output;
    printList(Inventory{}, output);
    EXPECT_EQ(output.str(), "The library is empty.\n");
}

TEST(DisplayStats, CountsBothLoanStates) {
    Inventory books;
    books.add({1, "One", "Author", 2020, false});
    std::ostringstream output;
    printStats(books, output);
    EXPECT_EQ(output.str(), "Total: 1 | Available: 0 | Checked out: 1\n");
}
