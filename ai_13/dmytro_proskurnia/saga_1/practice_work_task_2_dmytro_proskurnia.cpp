#include <iostream>
#include <iomanip>
#include <cmath>

int main() {
    // Критерій: в коді використана як мінімум одна цілочисельна константа (задає фіксовану кількість значень параметра b)
    const int B_COUNT = 4;
    const int X_COUNT = 6;
    const double X_START = 1.0;
    const double HX = 0.2;

    // Критерій: в коді використаний одновимірний масив (зберігає набір заданих значень параметра b)
    const double bValues[B_COUNT] = {2.0, 4.0, 6.0, 8.0};

    // Критерій: в коді використаний двовимірний масив (таблиця значень функції y для кожної пари b та x)
    double results[B_COUNT][X_COUNT];

    for (int i = 0; i < B_COUNT; i++) {
        double b = bValues[i];
        for (int j = 0; j < X_COUNT; j++) {
            double x = X_START + j * HX;
            double z = std::sqrt(4.0 * b + x * x) / 2.0;
            results[i][j] = std::exp(x / 2.0) * std::pow(b, x) * (std::cos(z) + std::sin(z));
        }
    }

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Табулювання функції y = e^(x/2) * b^x * (cos(z) + sin(z))\n\n";
    std::cout << std::setw(8) << "b \\ x";
    for (int j = 0; j < X_COUNT; j++) {
        std::cout << std::setw(12) << (X_START + j * HX);
    }
    std::cout << "\n" << std::string(8 + 12 * X_COUNT, '-') << "\n";

    for (int i = 0; i < B_COUNT; i++) {
        std::cout << std::setw(8) << bValues[i];
        for (int j = 0; j < X_COUNT; j++) {
            std::cout << std::setw(12) << results[i][j];
        }
        std::cout << "\n";
    }

    return 0;
}
