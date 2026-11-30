#pragma once

#include "book.h"
#include <cstddef>
#include <optional>
#include <unordered_map>
#include <vector>

namespace library {

enum class LoanResult { Success, NotFound, AlreadyCheckedOut, AlreadyAvailable };

class Inventory {
public:
    bool add(const Book& book);
    std::optional<Book> find(int id) const;
    LoanResult checkOut(int id);
    LoanResult returnBook(int id);
    bool remove(int id);
    std::vector<Book> list() const;
    std::size_t availableCount() const;
    std::size_t size() const { return books_.size(); }

private:
    std::unordered_map<int, Book> books_;
};

}  // namespace library
