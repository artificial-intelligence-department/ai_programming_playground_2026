#include<iostream>
#include<iomanip>
#include<cmath>

int main()
{
    // Критерій 3: використана дійсна з подвійною точністю змінна
    double a = 0.3, b = 0.9, x = 0.53;

    // Критерій 14: використано математичні операції та математичні функції
    double Y = (std::pow(a, 2 * x) + std::pow(b, -x) * std::cos(a + b) * x) / std::abs(x + 1);
    double R = std::sqrt(x * x + b) - b*b * std::pow(std::sin(x + a), 3) / x;

    std::cout << std::fixed << std::setprecision(13)
              << "Y: " << Y << std::endl << "R: " << R << std::endl;
    return 0;
}
