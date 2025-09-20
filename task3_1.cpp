#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <algorithm>
#include "task3.h"

void printMatrix(const std::vector<std::vector<double>>& matrix) {
    int n = matrix.size();
    for (int i = 0; i < n; i++) {
        std::cout << "[" << i << "]: ";
        for (int j = 0; j <= n; j++) {
            if (j == n) std::cout << "| ";
            std::cout << std::setw(10) << std::fixed << std::setprecision(4) << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

std::vector<double> gaussWithPivoting(std::vector<std::vector<double>> augmentedMatrix) {
    int n = augmentedMatrix.size();

    std::cout << "Начальная матрица:" << std::endl;
    printMatrix(augmentedMatrix);

    // прямой ход
    for (int col = 0; col < n; col++) {
        std::cout << "Исключаем переменную x" << col + 1 << std::endl;

        // поиск главного элемента в столбце 
        int maxRow = col;
        for (int row = col + 1; row < n; row++) {
            if (fabs(augmentedMatrix[row][col]) > fabs(augmentedMatrix[maxRow][col])) {
                maxRow = row;
            }
        }

        std::cout << "Главный элемент в столбце " << col + 1 << ": a[" << maxRow << "][" << col << "] = "
            << augmentedMatrix[maxRow][col] << std::endl;

        if (maxRow != col) {
            swap(augmentedMatrix[col], augmentedMatrix[maxRow]);
            std::cout << "Перестановка строк " << col << " и " << maxRow << std::endl;
        }

        std::cout << "Матрица после перестановки:" << std::endl;
        printMatrix(augmentedMatrix);

        double pivot = augmentedMatrix[col][col];

        std::cout << "Нормализация строки " << col << " (деление на ведущий элемент " << pivot << ")" << std::endl;
        for (int j = col; j <= n; j++) {
            augmentedMatrix[col][j] /= pivot;
        }

        std::cout << "Матрица после нормализации:" << std::endl;
        printMatrix(augmentedMatrix);

        std::cout << "Исключение элементов ниже позиции [" << col << "][" << col << "]" << std::endl;
        for (int i = col + 1; i < n; i++) {
            double factor = augmentedMatrix[i][col];

            for (int j = col; j <= n; j++) {
                augmentedMatrix[i][j] -= factor * augmentedMatrix[col][j];
            }
        }

        std::cout << "Матрица после исключения:" << std::endl;
        printMatrix(augmentedMatrix);
        std::cout << std::endl;
    }

    std::cout << "Финальная матрица:" << std::endl;
    printMatrix(augmentedMatrix);

    std::cout << "Считаем корни" << std::endl;
    std::vector<double> solution(n);
    for (int i = n - 1; i >= 0; i--) {
        solution[i] = augmentedMatrix[i][n];
        std::cout << "x" << i + 1 << " = " << solution[i];

        for (int j = i + 1; j < n; j++) {
            solution[i] -= augmentedMatrix[i][j] * solution[j];
            std::cout << " - (" << augmentedMatrix[i][j] << " * " << solution[j] << ")";
        }

        solution[i] /= augmentedMatrix[i][i];
        std::cout << " / " << augmentedMatrix[i][i] << " = " << solution[i] << std::endl;
    }

    return solution;
}

void task3_1() {
    double M_val = 0.87;
    double N_val = -0.19;
    double P_val = 1.08;

    std::vector<std::vector<double>> augmentedMatrix = {
        {M_val, -0.04, 0.21, -0.18, -1.24},
        {0.25, -1.23, N_val, -0.09, P_val},
        {-0.21, N_val, 0.8, -0.13, 2.56},
        {0.15, -1.31, 0.06, P_val, M_val}
    };

    try {
        std::vector<double> solution = gaussWithPivoting(augmentedMatrix);

        std::cout << "Ответ: " << std::endl;
        std::cout  << std::endl;
        for (int i = 0; i < solution.size(); i++) {
            std::cout << "x" << i + 1 << " = " << solution[i] << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
}
