#include "csv.h"
#include "number.h"

#include <stdexcept>
#include <istream>

namespace library {
namespace {

enum class FieldMode { Start, Plain, Quoted, Closed };

struct RowReader {
    std::vector<std::string> fields{std::string{}};
    FieldMode mode = FieldMode::Start;
};

const std::string csvHeader = "id,title,author,year,available";

std::string stripCarriageReturn(std::string line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line;
}

void readHeader(std::istream& input) {
    std::string header;
    if (!std::getline(input, header) || stripCarriageReturn(header) != csvHeader)
        throw std::runtime_error("Expected CSV header: " + csvHeader);
}

void loadRow(Inventory& books, const std::string& line, std::size_t number) {
    try {
        if (!books.add(parseBookRow(stripCarriageReturn(line))))
            throw std::runtime_error("Duplicate book ID");
    } catch (const std::runtime_error& error) {
        throw std::runtime_error("Line " + std::to_string(number) + ": " + error.what());
    }
}

void nextField(RowReader& row) {
    row.fields.emplace_back();
    row.mode = FieldMode::Start;
}

void readQuoted(RowReader& row, char c) {
    if (c == '"') row.mode = FieldMode::Closed;
    else row.fields.back() += c;
}

void readClosed(RowReader& row, char c) {
    if (c == ',') return nextField(row);
    if (c != '"') throw std::runtime_error("Unexpected text after closing quote");
    // A doubled quote inside a quoted field represents one literal quote.
    row.fields.back() += '"';
    row.mode = FieldMode::Quoted;
}

void readPlain(RowReader& row, char c) {
    if (c == ',') return nextField(row);
    if (c == '"' && row.mode != FieldMode::Start)
        throw std::runtime_error("Quote inside an unquoted field");
    if (c == '"') row.mode = FieldMode::Quoted;
    else { row.fields.back() += c; row.mode = FieldMode::Plain; }
}

void readCharacter(RowReader& row, char c) {
    if (c == '\n' || c == '\r') throw std::runtime_error("Multiline fields unsupported");
    if (row.mode == FieldMode::Quoted) return readQuoted(row, c);
    if (row.mode == FieldMode::Closed) return readClosed(row, c);
    readPlain(row, c);
}

}  // namespace

std::vector<std::string> splitCsvRow(const std::string& line) {
    RowReader row;
    for (char c : line) readCharacter(row, c);
    if (row.mode == FieldMode::Quoted) throw std::runtime_error("Unclosed quoted field");
    return row.fields;
}

Book parseBookRow(const std::string& line) {
    const auto cells = splitCsvRow(line);
    if (cells.size() != 5) throw std::runtime_error("Expected exactly five columns");
    if (cells[4] != "true" && cells[4] != "false")
        throw std::runtime_error("Availability must be true or false");
    Book book{positiveInteger(cells[0]), cells[1], cells[2],
              positiveInteger(cells[3]), cells[4] == "true"};
    if (!validBook(book)) throw std::runtime_error("Invalid book fields or year");
    return book;
}

Inventory loadCsv(std::istream& input) {
    readHeader(input);
    Inventory books;
    std::string line;
    std::size_t number = 1;
    while (std::getline(input, line)) loadRow(books, line, ++number);
    if (!input.eof()) throw std::runtime_error("Failed while reading CSV");
    // A result exists only after every row succeeds; partial loads cannot escape.
    return books;
}

}  // namespace library
