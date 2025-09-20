#include <iostream>
#include <vector>
#include <iomanip>
#include <random>

void task1_1() {
    int N;
    std::cout << "Введите n: " << std::endl;
    std::cin >> N;
    std::vector<std::vector<int>> matrix(N, std::vector<int>(N));
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(-100, 100);

    for (auto& row : matrix)
        for (int& val : row)
            val = dist(gen);

    std::cout << "\nЗадание 1.1\n";
    std::cout << "Квадратная матрица " << N << "x" << N << "[-100;100]" << std::endl;
    for (const auto& row : matrix) {
        for (int val : row) std::cout << std::setw(5) << val;
        std::cout << '\n';
    }

    int maxPositiveCount = -1;
    int targetRow = 0;

    for (int i = 0; i < N; ++i) {
        int positiveCount = 0;
        for (int val : matrix[i]) {
            if (val > 0) {
                positiveCount++;
            }
        }

        if (positiveCount > maxPositiveCount) {
            maxPositiveCount = positiveCount;
            targetRow = i;
        }
    }

    std::vector<int> resultArray = matrix[targetRow];

    std::cout << "\nСтрока с наибольшим количеством положительных чисел: " << targetRow + 1;
    std::cout << " (количество положительных: " << maxPositiveCount << ")\n";
    std::cout << "Новый массив:\n";
    for (int val : resultArray)
        std::cout << val << ' ';
    std::cout << "\n\n";
}