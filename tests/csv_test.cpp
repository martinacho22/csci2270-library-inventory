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
