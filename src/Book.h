#pragma once
#include <string>

class Book {
public:
    std::string id, title, author, genre;
    int year;
    int copies;
    double price;

    // Валидация: год > 0, кол-во >= 0, цена >= 0, строки не пустые
    bool isValid() const {
        return year > 0 && copies >= 0 && price >= 0.0 &&
               !id.empty() && !title.empty() && !author.empty();
    }
};