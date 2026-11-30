#pragma once
#include "inventory.h"
#include <string>

namespace library {
Inventory loadFile(const std::string& path);
void exportNewFile(const Inventory& books, const std::string& path);
}
