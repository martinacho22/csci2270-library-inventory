#include "inventory.h"
#include <algorithm>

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

std::vector<Book> Inventory::list() const {
    std::vector<Book> result;
    for (const auto& entry : books_) result.push_back(entry.second);
    // Hash iteration is unspecified; sorting makes output stable for users.
    const auto byId = [](const Book& a, const Book& b) { return a.id < b.id; };
    std::sort(result.begin(), result.end(), byId);
    return result;
}

std::size_t Inventory::availableCount() const {
    const auto available = [](const auto& entry) { return entry.second.available; };
    return std::count_if(books_.begin(), books_.end(), available);
}

}  // namespace library
