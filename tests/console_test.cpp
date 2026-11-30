#include "console.h"
#include <gtest/gtest.h>
#include <sstream>

using namespace library;

class ConsoleTest : public testing::Test {
protected:
    Inventory books;
    std::ostringstream output;
    void SetUp() override { books.add({1, "One", "Author", 2020, true}); }
    std::string command(const std::string& text) {
        handleCommand(books, text, output);
        return output.str();
    }
};

TEST_F(ConsoleTest, FindsExistingBook) {
    EXPECT_NE(command("find 1").find("1 | One | Author | 2020 | Available"), std::string::npos);
}

TEST_F(ConsoleTest, ReportsMissingBook) {
    EXPECT_EQ(command("find 999"), "Book not found.\n");
}

TEST_F(ConsoleTest, ChecksOutBook) {
    command("checkout 1");
    EXPECT_FALSE(books.find(1)->available);
}

TEST_F(ConsoleTest, RejectsRepeatedCheckout) {
    books.checkOut(1);
    EXPECT_EQ(command("checkout 1"), "Book is already checked out.\n");
}

TEST_F(ConsoleTest, ReturnsBook) {
    books.checkOut(1);
    command("return 1");
    EXPECT_TRUE(books.find(1)->available);
}

TEST_F(ConsoleTest, RejectsRepeatedReturn) {
    EXPECT_EQ(command("return 1"), "Book is already available.\n");
}

TEST_F(ConsoleTest, RemovesBook) {
    command("remove 1");
    EXPECT_FALSE(books.find(1));
}

TEST_F(ConsoleTest, ListsRecords) {
    EXPECT_NE(command("list").find("One"), std::string::npos);
}

TEST_F(ConsoleTest, ShowsCounts) {
    EXPECT_EQ(command("stats"), "Total: 1 | Available: 1 | Checked out: 0\n");
}

TEST_F(ConsoleTest, UnknownCommandDoesNotTerminateSession) {
    EXPECT_TRUE(handleCommand(books, "oops", output));
}

TEST_F(ConsoleTest, InvalidIdDoesNotMutateState) {
    command("checkout 1oops");
    EXPECT_TRUE(books.find(1)->available);
}

TEST_F(ConsoleTest, ExtraArgumentDoesNotMutateState) {
    command("remove 1 extra");
    EXPECT_EQ(books.size(), 1U);
}

TEST_F(ConsoleTest, EmptyLineIsHarmless) {
    EXPECT_EQ(command("   "), "");
}

TEST_F(ConsoleTest, TrimsSurroundingWhitespace) {
    EXPECT_EQ(command("  stats  "), "Total: 1 | Available: 1 | Checked out: 0\n");
}

TEST_F(ConsoleTest, QuitStopsSession) {
    EXPECT_FALSE(handleCommand(books, "quit", output));
}

TEST_F(ConsoleTest, QuitRejectsUnexpectedArgument) {
    EXPECT_TRUE(handleCommand(books, "quit now", output));
}

TEST_F(ConsoleTest, HelpListsExportCommand) {
    EXPECT_NE(command("help").find("export NEW_PATH"), std::string::npos);
}

TEST_F(ConsoleTest, EmptyExportPathReportsError) {
    EXPECT_EQ(command("export"), "Error: Supply a new CSV path\n");
}

TEST_F(ConsoleTest, EndOfInputExitsCleanly) {
    std::istringstream input("");
    runConsole(books, input, output);
    EXPECT_NE(output.str().find("Goodbye."), std::string::npos);
}

TEST_F(ConsoleTest, QuitDoesNotExecuteLaterCommands) {
    std::istringstream input("quit\nremove 1\n");
    runConsole(books, input, output);
    EXPECT_EQ(books.size(), 1U);
}

TEST_F(ConsoleTest, RecoversAfterInvalidInput) {
    std::istringstream input("checkout nonsense\ncheckout 1\nquit\n");
    runConsole(books, input, output);
    EXPECT_FALSE(books.find(1)->available);
}
