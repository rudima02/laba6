#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include "task3.h"

std::vector<double> simpleIterationMethod(const std::vector<std::vector<double>>& matrix) {
    int n = matrix.size();
    std::vector<double> x(n, 0.0); // начальное приближение 
    std::vector<double> x_new(n, 0.0);

    for (int k = 0; k < MAX_ITER; k++) {
        for (int i = 0; i < n; i++) {
            double sum = 0.0;
            for (int j = 0; j < n; j++) {
                if (j != i) sum += (-matrix[i][j] / matrix[i][i]) * x[j];
            }
            x_new[i] = sum + matrix[i][n] / matrix[i][i];
        }

        
        double norm = 0.0;
        for (int i = 0; i < n; i++) norm += fabs(x_new[i] - x[i]);
        if (norm < EPS) break;

        x = x_new;
    }

    return x_new;
}

void task3_2() {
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
        std::vector<double> answer = simpleIterationMethod(augmentedMatrix);

        std::cout << std::endl << "Ответ методом простых итераций: " << std::endl;
        for (int i = 0; i < answer.size(); i++) {
            std::cout << "x" << i + 1 << " = " << std::fixed << std::setprecision(4) << answer[i] << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
}