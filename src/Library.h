#pragma once
#include <vector>
#include <string>
#include "Book.h"
#include "FileIO.h"

class Library {
private:
    std::vector<Book> books;
    std::string filename;

public:
    Library(const std::string& fname) : filename(fname) { load(); }
    
    void load() { books = FileIO::load(filename); }
    void save() { FileIO::save(filename, books); }

    bool addBook(const Book& b);
    bool editBook(const std::string& id, const Book& newBook);
    bool deleteBook(const std::string& id);
    
    void printAll() const;
    void searchByTitle(const std::string& title) const;
    void sortBooks(int choice);
    void showAnalytics() const;
};