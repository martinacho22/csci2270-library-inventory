#include "inventory.h"

namespace library {

bool Inventory::add(const Book& book) {
    if (!validBook(book)) return false;
    // emplace rejects duplicate IDs without replacing the original record.
    return books_.emplace(book.id, book).second;
}

}  // namespace library
