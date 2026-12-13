// Варіант 7

#include <iostream>
#include <cmath>

int main()
{
    double S, c, a = 16.5, b = 3.4, x = 0.61; // Вимога 3: Використання дійсних змінних з подвійною точністю (Для точнішого результату)

    double x_2 = x * x;
    double x_3 = x_2 * x;
    double x_plus_b_2 = (x + b) * (x + b);
    double tg_2 = pow(tan(x_plus_b_2), 2);

    c = (b * x_2) / (exp(a * x)); // Вимога 14: Використано математичні операції і функції (Для обчислення результату)

    double numerator = ((x_3 * tg_2) + a) * c;
    double denominator = sqrt((x + b));

    S = numerator / denominator;

    std::cout << S << std::endl;

    return 0;
}