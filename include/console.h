#pragma once
#include "inventory.h"
#include <iosfwd>
#include <string>

namespace library {
// False means quit; invalid commands report an error and keep the session alive.
bool handleCommand(Inventory& books, const std::string& line, std::ostream& output);
void runConsole(Inventory& books, std::istream& input, std::ostream& output);
}
