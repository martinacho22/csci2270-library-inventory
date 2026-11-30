#pragma once
#include "inventory.h"
#include <iosfwd>

namespace library {
void printBook(const Book& book, std::ostream& output);
void printList(const Inventory& books, std::ostream& output);
void printStats(const Inventory& books, std::ostream& output);
void printHelp(std::ostream& output);
}
