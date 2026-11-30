#include "number.h"
#include <charconv>
#include <stdexcept>

namespace library {

int positiveInteger(const std::string& text) {
    int value = 0;
    const char* end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    // Require the entire token: "12abc" must not silently become ID 12.
    if (parsed.ec != std::errc{} || parsed.ptr != end || value <= 0)
        throw std::runtime_error("Expected a positive integer within int range");
    return value;
}

}  // namespace library
