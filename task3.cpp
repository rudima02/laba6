#include <iostream>
#include "task3.h"

void task3() {
    int choice;
    do {
        std::cout << "\nРешение системы линейных уравнений\n";
        std::cout << "1. Метод Гаусса с выбором главного элемента\n";
        std::cout << "2. Метод простых итераций\n";
        std::cout << "3. Метой Зейделя\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите метод: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            task3_1();
            break;
        case 2:
            task3_2();
            break;
        case 3:
            task3_3();
            break;
        case 0:
            std::cout << "Выход\n";
            break;
        default:
            std::cout << "попробуйте 0-3\n";
        }
    } while (choice != 0);
}
