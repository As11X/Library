#include "Library.h"
#include <iostream>
#include <limits>

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

class Menu {
private:
    Library lib;
public:
    Menu(const std::string& fname) : lib(fname) {}

    void run() {
        int choice = 0;
        while (true) {
            std::cout << "\n=== Меню Библиотеки ===\n";
            std::cout << "1. Показать все книги\n";
            std::cout << "2. Добавить книгу\n";
            std::cout << "3. Редактировать книгу по ID\n";
            std::cout << "4. Удалить книгу по ID\n";
            std::cout << "5. Поиск по названию\n";
            std::cout << "6. Сортировка (1-год, 2-экз, 3-название)\n";
            std::cout << "7. Аналитика\n";
            std::cout << "8. Сохранить и выйти\n";
            std::cout << "Выберите действие: ";

            if (!(std::cin >> choice)) {
                clearInput();
                std::cout << "Ошибка ввода. Попробуйте снова.\n";
                continue;
            }
            clearInput(); // Очистка символа новой строки

            if (choice == 8) {
                lib.save();
                std::cout << "Данные сохранены. До свидания!\n";
                break;
            }

            switch (choice) {
                case 1: lib.printAll(); break;
                case 2: {
                    Book b;
                    std::cout << "ID: "; std::getline(std::cin, b.id);
                    std::cout << "Название: "; std::getline(std::cin, b.title);
                    std::cout << "Автор: "; std::getline(std::cin, b.author);
                    std::cout << "Жанр: "; std::getline(std::cin, b.genre);
                    std::cout << "Год: "; std::cin >> b.year;
                    std::cout << "Кол-во: "; std::cin >> b.copies;
                    std::cout << "Цена: "; std::cin >> b.price;
                    clearInput();
                    if (lib.addBook(b)) std::cout << "Книга успешно добавлена!\n";
                    else std::cout << "Ошибка: невалидные данные или ID уже существует.\n";
                    break;
                }
                case 3: {
                    Book b;
                    std::string id;
                    std::cout << "ID книги для редактирования: "; std::getline(std::cin, id);
                    std::cout << "Новое название: "; std::getline(std::cin, b.title);
                    std::cout << "Новый автор: "; std::getline(std::cin, b.author);
                    std::cout << "Новый жанр: "; std::getline(std::cin, b.genre);
                    std::cout << "Новый год: "; std::cin >> b.year;
                    std::cout << "Новое кол-во: "; std::cin >> b.copies;
                    std::cout << "Новая цена: "; std::cin >> b.price;
                    clearInput();
                    b.id = id; // Сохраняем ID
                    if (lib.editBook(id, b)) std::cout << "Книга обновлена.\n";
                    else std::cout << "Книга не найдена или невалидные данные.\n";
                    break;
                }
                case 4: {
                    std::string id;
                    std::cout << "ID для удаления: "; std::getline(std::cin, id);
                    if (lib.deleteBook(id)) std::cout << "Книга удалена.\n";
                    else std::cout << "Книга не найдена.\n";
                    break;
                }
                case 5: {
                    std::string title;
                    std::cout << "Введите часть названия: "; std::getline(std::cin, title);
                    lib.searchByTitle(title);
                    break;
                }
                case 6: {
                    int sortChoice;
                    std::cout << "Сортировать по: 1-год, 2-экземпляры, 3-название: ";
                    std::cin >> sortChoice;
                    clearInput();
                    lib.sortBooks(sortChoice);
                    std::cout << "Каталог отсортирован.\n";
                    break;
                }
                case 7: lib.showAnalytics(); break;
                default: std::cout << "Неверный выбор. Попробуйте снова.\n";
            }
        }
    }
};

// Временное объявление для main.cpp, чтобы не создавать лишний файл Menu.h
void startMenu(const std::string& filename) {
    Menu menu(filename);
    menu.run();
}