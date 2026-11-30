#pragma once

#include <string>

namespace library {

// One record is one physical copy. Titles need not be unique; IDs must be.
struct Book {
    int id;
    std::string title;
    std::string author;
    int year;
    bool available = true;
};

bool validBook(const Book& book);

}  // namespace library
