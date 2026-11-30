#pragma once

#include "inventory.h"
#include <iosfwd>
#include <string>
#include <vector>

namespace library {

std::vector<std::string> splitCsvRow(const std::string& line);
Book parseBookRow(const std::string& line);
Inventory loadCsv(std::istream& input);
void writeCsv(const Inventory& books, std::ostream& output);

}  // namespace library
