#include <iostream>
#include <vector>
#include <iomanip>
#include <random>
#include <thread>
#include <chrono>
#include "task1_3.h"

int countNeighbors(const std::vector<std::vector<bool>>& grid, int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dy == 0 && dx == 0) continue;
            int ny = y + dy;
            int nx = x + dx;
            if (ny >= 0 && ny < HEIGHT && nx >= 0 && nx < WIDTH) {
                count += grid[ny][nx];
            }
        }
    }
    return count;
}


void printGrid(const std::vector<std::vector<bool>>& grid, int generation) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
    std::cout << "Поколение: " << generation << "\n";

    std::cout << "+";
    for (int x = 0; x < WIDTH; ++x) std::cout << "-";
    std::cout << "+\n";

    for (int y = 0; y < HEIGHT; ++y) {
        std::cout << "|";
        for (int x = 0; x < WIDTH; ++x)
            std::cout << (grid[y][x] ? ALIVE : DEAD);
        std::cout << "|\n";
    }

    std::cout << "+";
    for (int x = 0; x < WIDTH; ++x) std::cout << "-";
    std::cout << "+\n";
}


std::vector<std::vector<bool>> nextGenClassic(const std::vector<std::vector<bool>>& grid) {
    std::vector<std::vector<bool>> next = grid;
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int n = countNeighbors(grid, y, x);
            next[y][x] = (grid[y][x]) ? (n == 2 || n == 3) : (n == 3);
        }
    }
    return next;
}


std::vector<std::vector<bool>> nextGenStrong(const std::vector<std::vector<bool>>& grid) {
    std::vector<std::vector<bool>> next = grid;
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int n = countNeighbors(grid, y, x);
            if (grid[y][x])
                next[y][x] = (n == 2 || n == 3 || n == 4); 
            else
                next[y][x] = (n == 3);
        }
    }
    return next;
}


void randomFill(std::vector<std::vector<bool>>& grid, double aliveProbability) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dist(0.0, 1.0);
    for (int y = 0; y < HEIGHT; ++y)
        for (int x = 0; x < WIDTH; ++x)
            grid[y][x] = (dist(gen) < aliveProbability);
}

void addGlider(std::vector<std::vector<bool>>& g, int y, int x) {
    g[y % HEIGHT][(x + 1) % WIDTH] = true;
    g[(y + 1) % HEIGHT][(x + 2) % WIDTH] = true;
    g[(y + 2) % HEIGHT][x % WIDTH] = true;
    g[(y + 2) % HEIGHT][(x + 1) % WIDTH] = true;
    g[(y + 2) % HEIGHT][(x + 2) % WIDTH] = true;
}

void addLWSS(std::vector<std::vector<bool>>& g, int y, int x) {
    g[y][x + 1] = g[y][x + 2] = g[y][x + 3] = g[y][x + 4] = true;
    g[y + 1][x] = g[y + 1][x + 4] = true;
    g[y + 2][x + 4] = true;
    g[y + 3][x] = g[y + 3][x + 3] = true;
}

void task1_3() {
    std::vector<std::vector<bool>> grid(HEIGHT, std::vector<bool>(WIDTH, false));

    int choice;
    std::cout << "Выберите фигуру/режим:\n1-Glider \n2-Lightweight Spaceship \n3-Случайная колония\n";
    std::cin >> choice;

    switch (choice) {
    case 1: addGlider(grid, 5, 5); break;
    case 2: addLWSS(grid, 5, 5); break;
    case 3: randomFill(grid, 0.15); break;
    }

    int ruleChoice;
    std::cout << "Выберите правила:\n 1-Классические \n2-Кастомные\n";
    std::cin >> ruleChoice;
    bool useCustom = (ruleChoice == 2);

    int generations;
    std::cout << "Введите количество поколений: ";
    std::cin >> generations;

    for (int i = 0; i < generations; i++) {
        printGrid(grid, i);
        grid = useCustom ? nextGenStrong(grid) : nextGenClassic(grid);
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}


