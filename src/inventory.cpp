#include "inventory.h"

namespace library {

bool Inventory::add(const Book& book) {
    if (!validBook(book)) return false;
    // emplace rejects duplicate IDs without replacing the original record.
    return books_.emplace(book.id, book).second;
}

std::optional<Book> Inventory::find(int id) const {
    const auto found = books_.find(id);
    if (found == books_.end()) return std::nullopt;
    // Return a copy so callers cannot bypass the inventory's validation.
    return found->second;
}

LoanResult Inventory::checkOut(int id) {
    auto found = books_.find(id);
    if (found == books_.end()) return LoanResult::NotFound;
    if (!found->second.available) return LoanResult::AlreadyCheckedOut;
    found->second.available = false;
    return LoanResult::Success;
}

LoanResult Inventory::returnBook(int id) {
    auto found = books_.find(id);
    if (found == books_.end()) return LoanResult::NotFound;
    if (found->second.available) return LoanResult::AlreadyAvailable;
    found->second.available = true;
    return LoanResult::Success;
}

bool Inventory::remove(int id) {
    return books_.erase(id) != 0;
}

}  // namespace library
