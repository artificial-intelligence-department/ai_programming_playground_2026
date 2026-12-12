#include<iostream>
#include<iomanip>

// Критерій 13: використано параметри та аргументи функції
double purchaseCost(double notebookPrice, double coverPrice, int count)
{
    return (notebookPrice + coverPrice) * count;
}

int main()
{
    double notebookPrice, coverPrice;
    int count;

    std::cout << "Обчислення вартості покупки." << std::endl;
    std::cout << "Ціна зошита (грн.) > ";
    std::cin >> notebookPrice;
    std::cout << "Ціна обкладинки (грн.) > ";
    std::cin >> coverPrice;
    std::cout << "Кількість комплектів > ";
    std::cin >> count;

    double cost = purchaseCost(notebookPrice, coverPrice, count);
    std::cout << std::fixed << std::setprecision(2)
              << "Вартість покупки: " << cost << " грн." << std::endl;

    int KOL;
    std::cout << std::endl << "Обчислення виробітку верстата." << std::endl;
    std::cout << "Кількість шайб за годину > ";
    std::cin >> KOL;

    int perShift = KOL * (8 - 1);
    int perDay = perShift * 2;
    int perMonth = perDay * (30 - 4);
    std::cout << "За зміну: " << perShift << std::endl
              << "За робочий день: " << perDay << std::endl
              << "За місяць: " << perMonth << std::endl;
    return 0;
}
