#include <iostream>
#include <locale>
#include "task1.h"
#include "task2.h"
#include "task3.h"
#include "task4.h"
int main() {
    setlocale(LC_ALL, "Russian");

    int choice;
    do {
        std::cout << "Выберите задание (0 - выход): ";
        std::cout << "\n1. Матрицы и Конвей";
        std::cout << "\n2. AES CBC";
        std::cout << "\n3. СЛАУ";
        std::cout << "\n4. Максимум бананов";
        std::cout << "\nВаш выбор: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            task1();
            break;
        case 2:
            task2();
            break;
        case 3:
            task3();
            break;
        case 4:
            task4();
            break;
        case 0:
            std::cout << "Выход.\n";
            break;
        default:
            std::cout << "Неверный номер задания.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}