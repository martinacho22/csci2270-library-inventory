#pragma once

#include "inventory.h"
#include <iosfwd>
#include <string>
#include <vector>

namespace library {

std::vector<std::string> splitCsvRow(const std::string& line);
Book parseBookRow(const std::string& line);

}  // namespace library
