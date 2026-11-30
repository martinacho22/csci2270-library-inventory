#include "console.h"
#include "display.h"
#include "files.h"
#include "number.h"
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <unordered_map>

namespace library {
namespace {

void requireNoArgument(const std::string& argument) {
    if (!argument.empty()) throw std::runtime_error("This command takes no argument");
}

std::string trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

void showList(Inventory& books, const std::string& argument, std::ostream& output) {
    requireNoArgument(argument);
    printList(books, output);
}

void showStats(Inventory& books, const std::string& argument, std::ostream& output) {
    requireNoArgument(argument);
    printStats(books, output);
}

void showHelp(Inventory&, const std::string& argument, std::ostream& output) {
    requireNoArgument(argument);
    printHelp(output);
}

void showBook(Inventory& books, const std::string& argument, std::ostream& output) {
    const auto book = books.find(positiveInteger(argument));
    if (book) printBook(*book, output);
    else output << "Book not found.\n";
}

void showLoanResult(LoanResult result, const std::string& success, std::ostream& output) {
    switch (result) {
        case LoanResult::Success: output << success << '\n'; break;
        case LoanResult::NotFound: output << "Book not found.\n"; break;
        case LoanResult::AlreadyCheckedOut: output << "Book is already checked out.\n"; break;
        case LoanResult::AlreadyAvailable: output << "Book is already available.\n"; break;
    }
}

void checkOut(Inventory& books, const std::string& argument, std::ostream& output) {
    showLoanResult(books.checkOut(positiveInteger(argument)), "Checked out.", output);
}

void returnBook(Inventory& books, const std::string& argument, std::ostream& output) {
    showLoanResult(books.returnBook(positiveInteger(argument)), "Returned.", output);
}

void removeBook(Inventory& books, const std::string& argument, std::ostream& output) {
    output << (books.remove(positiveInteger(argument)) ? "Removed.\n" : "Book not found.\n");
}

void exportBooks(Inventory& books, const std::string& argument, std::ostream& output) {
    if (argument.empty()) throw std::runtime_error("Supply a new CSV path");
    exportNewFile(books, argument);
    output << "Exported " << books.size() << " books to " << argument << '\n';
}

using Handler = void (*)(Inventory&, const std::string&, std::ostream&);
const std::unordered_map<std::string, Handler> handlers{
    {"list", showList}, {"stats", showStats}, {"help", showHelp}, {"find", showBook},
    {"checkout", checkOut}, {"return", returnBook}, {"remove", removeBook}, {"export", exportBooks}};

std::string readArgument(std::istream& input) {
    std::string argument;
    std::getline(input, argument);
    return trim(argument);
}

void callHandler(Inventory& books, const std::string& name,
                 const std::string& argument, std::ostream& output) {
    const auto handler = handlers.find(name);
    if (handler == handlers.end()) throw std::runtime_error("Unknown command. Type help.");
    handler->second(books, argument, output);
}

bool dispatch(Inventory& books, const std::string& line, std::ostream& output) {
    std::istringstream input(line);
    std::string name;
    if (!(input >> name)) return true;
    const auto argument = readArgument(input);
    if (name == "quit") { requireNoArgument(argument); return false; }
    callHandler(books, name, argument, output);
    return true;
}

}  // namespace

bool handleCommand(Inventory& books, const std::string& line, std::ostream& output) {
    try { return dispatch(books, line, output); }
    catch (const std::runtime_error& error) { output << "Error: " << error.what() << '\n'; }
    return true;
}

void runConsole(Inventory& books, std::istream& input, std::ostream& output) {
    std::string line;
    output << "Library Inventory | " << books.size() << " books loaded\n";
    output << "Type help for commands. Changes are in memory until you export.\n";
    while (output << "> " << std::flush, std::getline(input, line)) {
        if (!handleCommand(books, line, output)) break;
    }
    output << "Goodbye.\n";
}

}  // namespace library
