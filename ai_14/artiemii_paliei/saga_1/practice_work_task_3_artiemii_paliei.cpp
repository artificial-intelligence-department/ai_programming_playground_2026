// Варіант 11

#include <iostream>
#include <stdio.h>
#include <cmath>

int main()
{
    std::cout << "=== Поїздка на дачу ===\n";
    double distance, consumption, price;

    std::cout << "Обчислення вартості поїздки на дачу і назад.\n";
    std::cout << "Введіть початкові дані:\n";

    do // Вимога 8: Використання циклу do while (Для перевірки коректності введеної відстані)
    {
        std::cout << "Відстань до дачі (км) > ";
        std::cin >> distance;

        if (distance <= 0)
            std::cout << "Помилка: відстань має бути більшою за нуль. Спробуйте ще раз.\n";
    } while (distance <= 0);

    do
    {
        std::cout << "Витрата бензину (літрів на 100 км пробігу) > ";
        std::cin >> consumption;

        if (consumption <= 0)
            std::cout << "Помилка: витрата бензину має бути більшою за нуль. Спробуйте ще раз.\n";
    } while (consumption <= 0);

    do
    {
        std::cout << "Ціна літра бензину (грн.) > ";
        std::cin >> price;

        if (price <= 0)
            std::cout << "Помилка: ціна має бути більшою за нуль. Спробуйте ще раз.\n";
    } while (price <= 0);

    double total_cost = (distance * 2.0 / 100.0) * consumption * price;
    double rounded_cost = std::round(total_cost * 100.0) / 100.0;

    printf("Поїздка на дачу і назад обійдеться в %.2f грн\n", rounded_cost);

    std::cout << "=== Струм у колі ===\n";

    double voltage, resistance;

    std::cout << "Обчислення сили струму в електричному ланцюзі.\n";
    std::cout << "Введіть початкові дані:\n";

    std::cout << "Напруга (В) > ";
    std::cin >> voltage;

    do
    {
        std::cout << "Опір (Ом) > ";
        std::cin >> resistance;

        if (resistance <= 0)
            std::cout << "Помилка: опір має бути більшим за нуль. Спробуйте ще раз.\n";
    } while (resistance <= 0);

    double current = voltage / resistance;
    printf("Сила струму становить %.2f А.\n", current);

    return 0;
}