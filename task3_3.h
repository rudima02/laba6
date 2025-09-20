#pragma once
#include <vector>
#include <iostream>
#include <iomanip>
#include <cmath>

const double EPS_ZEIDEL = 1e-3;
const int MAX_ITER_ZEIDEL = 1000;

std::vector<double> zeidelMethod(const std::vector<std::vector<double>>& matrix);

void task3_3();
