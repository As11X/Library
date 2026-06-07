#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

// Объявление функции из Menu.cpp
void startMenu(const std::string& filename);

int main() {
    // Корректное отображение кириллицы в Windows
    #ifdef _WIN32
        SetConsoleOutputCP(65001);
        SetConsoleCP(65001);
    #endif

    std::cout << "Загрузка библиотечной системы...\n";
    startMenu("data/catalog.txt");
    
    return 0;
}