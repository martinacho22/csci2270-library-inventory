#include "console.h"
#include "display.h"
#include "files.h"
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

int showUsage() {
    std::cout << "Usage: library_inventory [CSV_PATH]\n";
    library::printHelp(std::cout);
    return 0;
}

int start(int argc, char* argv[]) {
    if (argc > 2) throw std::runtime_error("Usage: library_inventory [CSV_PATH]");
    if (argc == 2 && std::string(argv[1]) == "--help") return showUsage();
    auto books = library::loadFile(argc == 2 ? argv[1] : "data/books.csv");
    library::runConsole(books, std::cin, std::cout);
    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    try { return start(argc, argv); }
    catch (const std::exception& error) { std::cerr << "Error: " << error.what() << '\n'; }
    return 1;
}
