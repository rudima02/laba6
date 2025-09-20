#pragma once
#include <vector>


const int HEIGHT = 25;
const int WIDTH = 50;
const char ALIVE = 'O';
const char DEAD = ' ';


int countNeighbors(const std::vector<std::vector<bool>>& grid, int y, int x);
void printGrid(const std::vector<std::vector<bool>>& grid, int generation);
std::vector<std::vector<bool>> nextGenClassic(const std::vector<std::vector<bool>>& grid);
std::vector<std::vector<bool>> nextGenStrong(const std::vector<std::vector<bool>>& grid);
void randomFill(std::vector<std::vector<bool>>& grid, double aliveProbability = 0.2);


void addGlider(std::vector<std::vector<bool>>& grid, int y, int x);
void addLWSS(std::vector<std::vector<bool>>& grid, int y, int x);

void task1_3();