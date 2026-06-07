#include "Library.h"
#include <iostream>
#include <algorithm>
#include <cctype>

bool Library::addBook(const Book& b) {
    if (!b.isValid()) return false;
    for (const auto& book : books) {
        if (book.id == b.id) return false; // Уникальный ID
    }
    books.push_back(b);
    return true;
}

bool Library::editBook(const std::string& id, const Book& newBook) {
    if (!newBook.isValid()) return false;
    for (auto& b : books) {
        if (b.id == id) {
            b = newBook;
            return true;
        }
    }
    return false;
}

bool Library::deleteBook(const std::string& id) {
    auto it = std::find_if(books.begin(), books.end(),
        [&id](const Book& b) { return b.id == id; });
    if (it != books.end()) {
        books.erase(it);
        return true;
    }
    return false;
}

void Library::printAll() const {
    if (books.empty()) { std::cout << "Каталог пуст.\n"; return; }
    for (const auto& b : books) {
        std::cout << b.id << " | " << b.title << " | " << b.author 
                  << " | " << b.year << " | " << b.copies << " | " << b.price << " руб.\n";
    }
}

void Library::searchByTitle(const std::string& title) const {
    std::string lowerTitle = title;
    std::transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
    
    bool found = false;
    for (const auto& b : books) {
        std::string lowerBTitle = b.title;
        std::transform(lowerBTitle.begin(), lowerBTitle.end(), lowerBTitle.begin(), ::tolower);
        if (lowerBTitle.find(lowerTitle) != std::string::npos) {
            std::cout << b.id << " | " << b.title << " | " << b.author << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "Ничего не найдено.\n";
}

void Library::sortBooks(int choice) {
    if (choice == 1) {
        std::sort(books.begin(), books.end(), [](const Book& a, const Book& b) { return a.year < b.year; });
    } else if (choice == 2) {
        std::sort(books.begin(), books.end(), [](const Book& a, const Book& b) { return a.copies < b.copies; });
    } else if (choice == 3) {
        std::sort(books.begin(), books.end(), [](const Book& a, const Book& b) { return a.title < b.title; });
    }
}

void Library::showAnalytics() const {
    double totalCost = 0;
    int restockCount = 0;
    std::vector<Book> expensive = books;
    std::sort(expensive.begin(), expensive.end(), [](const Book& a, const Book& b) { return a.price > b.price; });

    std::cout << "\n--- Аналитика ---\n";
    for (const auto& b : books) {
        totalCost += b.price * b.copies;
        if (b.copies <= 2) restockCount++;
    }
    std::cout << "1. Общая стоимость фонда: " << totalCost << " руб.\n";
    std::cout << "2. Книг, требующих пополнения (<=2 шт): " << restockCount << "\n";
    std::cout << "3. Топ-3 самых дорогих:\n";
    for (size_t i = 0; i < std::min(size_t(3), expensive.size()); ++i) {
        std::cout << "   - " << expensive[i].title << " (" << expensive[i].price << " руб.)\n";
    }
}