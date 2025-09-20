#include <iostream>
#include <vector>
#include <iomanip>
#include <random>
#include <map>
#include <set>

void task1_2() {
    int M, N;
    std::cin >> M >> N;
    std::vector<std::vector<int>> matrix(M, std::vector<int>(N));
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(100, 150);

    for (auto& row : matrix)
        for (int& val : row)
            val = dist(gen);

    std::cout << "\nЗадание 1.2\n";
    std::cout << "Матрица " << M << "x" << N << "[100; 150]:\n";
    for (const auto& row : matrix) {
        for (int val : row) std::cout << std::setw(5) << val;
        std::cout << '\n';
    }

    std::map<int, int> frequencyMap;
    for (const auto& row : matrix) {
        for (int val : row) {
            frequencyMap[val]++;
        }
    }

    int maxFrequency = 0;
    std::set<int> mostFrequentNumbers;

    for (const auto& pair : frequencyMap) {
        if (pair.second > maxFrequency) {
            maxFrequency = pair.second;
            mostFrequentNumbers.clear();
            mostFrequentNumbers.insert(pair.first);
        }
        else if (pair.second == maxFrequency) {
            mostFrequentNumbers.insert(pair.first);
        }
    }

    std::cout << "\nРезультат анализа частоты чисел:\n";
    if (maxFrequency == 1) {
        std::cout << "Все числа встречаются только один раз.\n";
    }
    else {
        std::cout << "Число(а), встречающее(иеся) наибольшее количество раз (" << maxFrequency << " раз): ";
        for (int num : mostFrequentNumbers) {
            std::cout << num << " ";
        }
    }
}