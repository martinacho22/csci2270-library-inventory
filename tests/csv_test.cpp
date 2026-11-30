#include "csv.h"
#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>

using namespace library;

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
