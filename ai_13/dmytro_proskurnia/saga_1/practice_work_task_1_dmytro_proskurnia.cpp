#include <iostream>
#include <iomanip>
#include <cmath>

// Критерій: в коді використано параметри та аргументи функції (передаємо значення a, b, x у функцію для обчислення alpha)
double calcAlpha(double a, double b, double x) {
    // Критерій: в коді використано математичні операції та математичні функції (pow, sin, sqrt, fabs для обчислення виразу за формулою)
    double numerator = std::pow(a, x) + std::pow(b, -x) * std::sin(a - b);
    double denominator = std::sqrt(std::fabs(a - b));
    return numerator / denominator;
}

double calcBeta(double a, double b, double x) {
    return a * std::exp(-std::sqrt(a)) * std::cos((b * x) / a);
}

int main() {
    // Критерій: в коді використана як мінімум одна дійсна змінна (float для зберігання вхідних параметрів варіанта)
    float a = 0.5f;
    float b = 2.9f;
    float x = 0.3f;

    // Критерій: в коді використана як мінімум одна дійсна з подвійною точністю змінна (double для точного збереження результатів обчислень)
    double alpha = calcAlpha(a, b, x);
    double beta = calcBeta(a, b, x);

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Початкові дані: a = " << a << ", b = " << b << ", x = " << x << "\n";
    std::cout << "alpha = " << alpha << "\n";
    std::cout << "beta  = " << beta << "\n";

    return 0;
}
