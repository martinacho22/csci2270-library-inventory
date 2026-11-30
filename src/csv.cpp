#include "csv.h"
#include "number.h"

#include <stdexcept>
#include <istream>
#include <ostream>

namespace library {
namespace {

enum class FieldMode { Start, Plain, Quoted, Closed };

struct RowReader {
    std::vector<std::string> fields{std::string{}};
    FieldMode mode = FieldMode::Start;
};

const std::string csvHeader = "id,title,author,year,available";

bool parseAvailability(const std::string& text) {
    if (text != "true" && text != "false")
        throw std::runtime_error("Availability must be true or false");
    return text == "true";
}

std::string quoteField(const std::string& text) {
    std::string result = "\"";
    for (char c : text) result += (c == '"' ? std::string("\"\"") : std::string(1, c));
    return result + '"';
}

void writeBook(const Book& book, std::ostream& output) {
    output << book.id << ',' << quoteField(book.title) << ',' << quoteField(book.author)
           << ',' << book.year << ',' << (book.available ? "true" : "false") << '\n';
}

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
    Book book{positiveInteger(cells[0]), cells[1], cells[2],
              positiveInteger(cells[3]), parseAvailability(cells[4])};
    if (!validBook(book)) throw std::runtime_error("Invalid book fields or year");
    return book;
}

// A result exists only after every row succeeds; partial loads cannot escape.
Inventory loadCsv(std::istream& input) {
    readHeader(input);
    Inventory books;
    std::string line;
    std::size_t number = 1;
    while (std::getline(input, line)) loadRow(books, line, ++number);
    if (!input.eof()) throw std::runtime_error("Failed while reading CSV");
    return books;
}

void writeCsv(const Inventory& books, std::ostream& output) {
    output << csvHeader << '\n';
    for (const auto& book : books.list()) writeBook(book, output);
    output.flush();
    if (!output) throw std::runtime_error("Could not finish writing CSV");
}

}  // namespace library
