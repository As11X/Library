#pragma once
#include <vector>
#include <string>
#include "Book.h"

class FileIO {
public:
    static std::vector<Book> load(const std::string& filename);
    static void save(const std::string& filename, const std::vector<Book>& books);
};