#include "task3_3.h"

std::vector<double> zeidelMethod(const std::vector<std::vector<double>>& matrix) {
    int n = matrix.size();
    std::vector<double> x(n, 0.0);     // начальное приближение
    std::vector<double> x_old(n, 0.0);

    /*std::cout << "Начальное приближение:\n";
    for (int i = 0; i < n; i++) std::cout << "x" << i + 1 << " = " << x[i] << "  ";
    std::cout << "\n\n";*/

    for (int k = 0; k < MAX_ITER_ZEIDEL; k++) {
        /*std::cout << "Итерация " << k + 1 << std::endl;*/

        for (int i = 0; i < n; i++) {
            double sum = 0.0;

            for (int j = 0; j < i; j++)
                sum += (-matrix[i][j] / matrix[i][i]) * x[j];

            for (int j = i + 1; j < n; j++)
                sum += (-matrix[i][j] / matrix[i][i]) * x_old[j];

            x[i] = sum + matrix[i][n] / matrix[i][i];

            std::cout << "x" << i + 1 << " = " << x[i] << " (изменение: "
                << x[i] - x_old[i] << ")\n";
        }

        double norm = 0.0;
        for (int i = 0; i < n; i++) norm += fabs(x[i] - x_old[i]);
        std::cout << "Норма изменения: " << norm << "\n\n";


        x_old = x;
    }

    return x;
}

void task3_3() {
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
        std::vector<double> solution = zeidelMethod(augmentedMatrix);

        std::cout << "Ответ методом Зейделя: " << std::endl;
        for (int i = 0; i < solution.size(); i++) {
            std::cout << "x" << i + 1 << " = "
                << std::fixed << std::setprecision(4) << solution[i] << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
}
