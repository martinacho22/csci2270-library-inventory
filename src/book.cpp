#include "book.h"

#include <algorithm>
#include <cctype>

namespace library {
namespace {

bool validText(const std::string& text) {
    const auto visible = [](unsigned char c) { return !std::isspace(c); };
    const auto control = [](unsigned char c) { return std::iscntrl(c); };
    return std::any_of(text.begin(), text.end(), visible) &&
           std::none_of(text.begin(), text.end(), control);
}

}  // namespace

bool validBook(const Book& book) {
    return book.id > 0 && book.year >= 1 && book.year <= 9999 &&
           validText(book.title) && validText(book.author);
}

}  // namespace library
