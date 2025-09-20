#include <iostream>
#include "task1_1.h"
#include "task1_2.h"
#include "task1_3.h"

void task1() {
    int subchoice;
    do {
        std::cout << "\nВыберите задание (0 - выход):";
        std::cout << "\n1. Квадратная матрица";
        std::cout << "\n2. Матрица MxN";
        std::cout << "\n3. Клеточный автомат";
        std::cout << "\n0. Назад";
        std::cout << "\nВаш выбор: ";
        std::cin >> subchoice;

        switch (subchoice) {
        case 1:
            task1_1();
            break;
        case 2:
            task1_2();
            break;
        case 3:
            task1_3();
            break;
        case 0:
            std::cout << "Возврат в главное меню.\n";
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова.\n";
            break;
        }
    } while (subchoice != 0);
}