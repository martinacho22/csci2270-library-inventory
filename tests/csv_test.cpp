#include "csv.h"
#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>

using namespace library;

namespace {
const std::string header = "id,title,author,year,available\n";
const std::string firstRow = "1,River Guide,Sam Reed,2020,true\n";
}

TEST(CsvFields, SplitsPlainFields) {
    EXPECT_EQ(splitCsvRow("a,b,c"), (std::vector<std::string>{"a", "b", "c"}));
}

TEST(CsvFields, KeepsCommaInsideQuotedField) {
    EXPECT_EQ(splitCsvRow("\"a,b\",c"), (std::vector<std::string>{"a,b", "c"}));
}

TEST(CsvFields, DecodesDoubledQuotes) {
    EXPECT_EQ(splitCsvRow("\"Say \"\"hi\"\"\""),
              (std::vector<std::string>{"Say \"hi\""}));
}

TEST(CsvFields, PreservesEmptyTrailingField) {
    EXPECT_EQ(splitCsvRow("a,"), (std::vector<std::string>{"a", ""}));
}

TEST(CsvFields, RejectsUnclosedQuote) {
    EXPECT_THROW(splitCsvRow("\"unfinished"), std::runtime_error);
}

TEST(CsvFields, RejectsTextAfterClosingQuote) {
    EXPECT_THROW(splitCsvRow("\"a\"junk,b"), std::runtime_error);
}

TEST(CsvFields, RejectsQuoteInPlainField) {
    EXPECT_THROW(splitCsvRow("ab\"c,d"), std::runtime_error);
}

TEST(CsvFields, RejectsEmbeddedNewline) {
    EXPECT_THROW(splitCsvRow("\"a\nb\""), std::runtime_error);
}

TEST(CsvBook, ReadsAvailableStatus) {
    EXPECT_TRUE(parseBookRow("1,River Guide,Sam Reed,2020,true").available);
}

TEST(CsvBook, ReadsCheckedOutStatus) {
    EXPECT_FALSE(parseBookRow("1,River Guide,Sam Reed,2020,false").available);
}

TEST(CsvBook, ReadsQuotedTitle) {
    EXPECT_EQ(parseBookRow("1,\"River, Guide\",Sam Reed,2020,true").title, "River, Guide");
}

TEST(CsvWrite, WritesHeaderForEmptyLibrary) {
    std::ostringstream output;
    writeCsv(Inventory{}, output);
    EXPECT_EQ(output.str(), header);
}

TEST(CsvWrite, EscapesQuotesAndCommas) {
    Inventory books;
    books.add({1, "A, \"Book\"", "Author", 2020, true});
    std::ostringstream output;
    writeCsv(books, output);
    EXPECT_EQ(output.str(), header + "1,\"A, \"\"Book\"\"\",\"Author\",2020,true\n");
}

TEST(CsvWrite, RoundTripPreservesCheckout) {
    Inventory books;
    books.add({1, "One", "Author", 2020, false});
    std::ostringstream output;
    writeCsv(books, output);
    std::istringstream input(output.str());
    EXPECT_FALSE(loadCsv(input).find(1)->available);
}

TEST(CsvWrite, ReportsFailedOutputStream) {
    std::ostringstream output;
    output.setstate(std::ios::badbit);
    EXPECT_THROW(writeCsv(Inventory{}, output), std::runtime_error);
}

TEST(CsvLoad, LoadsEveryRecord) {
    std::istringstream input(header + firstRow + "2,Two,Author,2001,false\n");
    EXPECT_EQ(loadCsv(input).size(), 2U);
}

TEST(CsvLoad, AcceptsHeaderOnlyAsEmptyLibrary) {
    std::istringstream input(header);
    EXPECT_EQ(loadCsv(input).size(), 0U);
}

TEST(CsvLoad, RejectsEmptyFile) {
    std::istringstream input("");
    EXPECT_THROW(loadCsv(input), std::runtime_error);
}

TEST(CsvLoad, RejectsWrongHeader) {
    std::istringstream input("id,author,title,year,available\n" + firstRow);
    EXPECT_THROW(loadCsv(input), std::runtime_error);
}

TEST(CsvLoad, RejectsDuplicateId) {
    std::istringstream input(header + firstRow + firstRow);
    EXPECT_THROW(loadCsv(input), std::runtime_error);
}

TEST(CsvLoad, AcceptsWindowsLineEndings) {
    std::istringstream input("id,title,author,year,available\r\n1,One,Author,2001,true\r\n");
    EXPECT_EQ(loadCsv(input).size(), 1U);
}

TEST(CsvLoad, AcceptsLastRowWithoutNewline) {
    std::istringstream input(header + "1,One,Author,2001,true");
    EXPECT_EQ(loadCsv(input).size(), 1U);
}

TEST(CsvLoad, FailedLoadDoesNotReplaceExistingInventory) {
    Inventory books;
    books.add({7, "Keep", "Author", 2000, true});
    std::istringstream input(header + firstRow + firstRow);
    EXPECT_THROW(books = loadCsv(input), std::runtime_error);
    EXPECT_TRUE(books.find(7));
}

TEST(CsvLoad, ErrorIdentifiesTheBadLine) {
    std::istringstream input(header + firstRow + "bad\n");
    try { loadCsv(input); FAIL() << "Expected malformed row to fail"; }
    catch (const std::runtime_error& error) {
        EXPECT_EQ(std::string(error.what()), "Line 3: Expected exactly five columns");
    }
}

class InvalidBookRow : public testing::TestWithParam<const char*> {};

TEST_P(InvalidBookRow, RejectsInvalidRecord) {
    EXPECT_THROW(parseBookRow(GetParam()), std::runtime_error);
}

INSTANTIATE_TEST_SUITE_P(BadRows, InvalidBookRow, testing::Values(
    "", "1,Title,Author,2020", "1,Title,Author,2020,true,extra",
    "0,Title,Author,2020,true", "1,,Author,2020,true",
    "1,Title,   ,2020,true", "1,Title,Author,10000,true",
    "1,Title,Author,2020,yes", "1,Title,Author,2020,TRUE",
    "1,Title,Author,20xx,true"));
