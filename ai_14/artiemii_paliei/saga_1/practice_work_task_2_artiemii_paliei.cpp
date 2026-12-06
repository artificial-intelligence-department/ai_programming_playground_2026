// Варіант 22

#include <iostream>
#include <cmath>

int main()
{
    double x, y, r, a, b;
    bool in_range[5] = {};

    std::cout << "Введіть радіус і координати центра кола (x, y, R): "; // Вимога 15: Використання операторів виведення та введення даних (Для зчитування вхідних даних)
    std::cin >> a >> b >> r;

    for (int i = 0; i < 5; i++) // Вимога 10: Використання циклу for (Для повторення операцій)
    {
        std::cout << "Координати точки " << i + 1 << ": ";
        std::cin >> x >> y;
        double vector_2 = pow(a - x, 2) + pow(b - y, 2);
        if (pow(r, 2) >= vector_2)
            in_range[i] = 1;
    }

    for (int i = 0; i < 5; i++)
    {
        if (in_range[i])
            std::cout<< "Точка " << i+1 << " лежить в окружності\n";
    }

    return 0;
}