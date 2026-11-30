#include "display.h"
#include <ostream>

namespace library {

void printBook(const Book& book, std::ostream& output) {
    output << book.id << " | " << book.title << " | " << book.author << " | "
           << book.year << " | " << (book.available ? "Available" : "Checked out") << '\n';
}

void printList(const Inventory& books, std::ostream& output) {
    if (books.size() == 0) { output << "The library is empty.\n"; return; }
    output << "ID | Title | Author | Year | Status\n";
    for (const auto& book : books.list()) printBook(book, output);
}

void printStats(const Inventory& books, std::ostream& output) {
    const auto available = books.availableCount();
    output << "Total: " << books.size() << " | Available: " << available
           << " | Checked out: " << books.size() - available << '\n';
}

void printHelp(std::ostream& output) {
    output << "Commands:\n"
           << "  list              List books in ID order\n"
           << "  find ID           Look up one book\n"
           << "  checkout ID       Check out an available book\n"
           << "  return ID         Return a checked-out book\n"
           << "  remove ID         Remove a record\n"
           << "  stats             Show availability counts\n"
           << "  export NEW_PATH   Save to a new CSV (spaces in path are allowed)\n"
           << "  help / quit       Show help / exit (unsaved changes are lost)\n";
}

}  // namespace library
