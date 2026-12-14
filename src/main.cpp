#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#ifdef _WIN32
#include <windows.h>
#endif
#include <chrono>
#include <string>
#include "Ecosystem.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    Ecosystem eco;
    eco.initWorld(8, 5, 2);

    std::cout << "=== Симуляция экосистемы (Вариант №1-7: Банан, Обезьяна, Ягуар) ===\n";
    std::cout << "Выберите режим работы:\n";
    std::cout << "1 - Автоматический (смена цикла каждые 2 секунды)\n";
    std::cout << "2 - Пошаговый (смена цикла по нажатию Enter)\n";
    std::cout << "Ваш выбор: ";

    int mode = 2;
    if (!(std::cin >> mode)) {
        mode = 2;
    }
    std::cin.ignore(10000, '\n'); 

    eco.render();

    if (mode == 1) {
        std::cout << "Автоматический режим запущен (нажмите Ctrl+C для остановки)...\n";
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(2));
            eco.step();
            eco.render();
        }
    } else {
        std::string input;
        while (true) {
            std::cout << "Нажмите Enter для следующего цикла (или введите 'q' для выхода): ";
            std::getline(std::cin, input);
            if (input == "q" || input == "Q") {
                break;
            }
            eco.step();
            eco.render();
        }
    }

    std::cout << "Симуляция завершена.\n";
    return 0;
}
