#include "FileIO.h"
#include <fstream>
#include <sstream>

std::vector<Book> FileIO::load(const std::string& filename) {
    std::vector<Book> books;
    std::ifstream file(filename);
    if (!file.is_open()) return books;

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        Book b;
        std::string token;
        // Чтение CSV формата: id,title,author,genre,year,copies,price
        if (std::getline(ss, b.id, ',') &&
            std::getline(ss, b.title, ',') &&
            std::getline(ss, b.author, ',') &&
            std::getline(ss, b.genre, ',') &&
            std::getline(ss, token, ',') && (b.year = std::stoi(token)) &&
            std::getline(ss, token, ',') && (b.copies = std::stoi(token)) &&
            std::getline(ss, token, ',') && (b.price = std::stod(token))) {
            
            if (b.isValid()) {
                books.push_back(b);
            }
        }
    }
    return books;
}

void FileIO::save(const std::string& filename, const std::vector<Book>& books) {
    std::ofstream file(filename);
    for (const auto& b : books) {
        file << b.id << "," << b.title << "," << b.author << ","
             << b.genre << "," << b.year << "," << b.copies << ","
             << b.price << "\n";
    }
}