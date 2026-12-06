// Розрахункова робота SAGA 1. Завдання 3, варіант 21: опір ланцюга та сума банківського внеску
// Автор: Illia Strazhets, група AI-13
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Критерій «цілочисельна константа»: кількість перерахунків внеску задана умовою і не змінюється під час роботи програми
const int RECALCULATIONS = 2;

// Критерій «своя структура даних»: Deposit об'єднує всі параметри внеску в один об'єкт
struct Deposit
{
    double initial;
    double rate;
    int years;
};

float readPositive(const string &prompt)
{
    float value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        // Критерій «оператори break і continue»: continue повертає до нового запиту після помилки, break виходить з циклу після коректного вводу
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: введіть число.\n";
            continue;
        }
        if (value <= 0)
        {
            cout << "Помилка: значення має бути додатним.\n";
            continue;
        }
        break;
    }
    return value;
}

// Критерій «рекурсивна функція»: сума після n перерахунків дорівнює сумі після n-1 перерахунків, збільшеній на ставку; база — 0 перерахунків
double depositAfter(double sum, double rate, int years)
{
    if (years == 0)
    {
        return sum;
    }
    return depositAfter(sum * (1.0 + rate), rate, years - 1);
}

int main()
{
    cout << fixed << setprecision(2);

    cout << "=== Обчислення 1: опір електричного ланцюга з двох послідовно з'єднаних опорів ===\n";
    cout << "Введіть початкові дані:\n";
    // Критерій «дійсна змінна»: float достатньо для значень опорів з двома знаками після коми
    float r1 = readPositive("Величина першого опору (Ом) > ");
    float r2 = readPositive("Величина другого опору (Ом) > ");
    float total = r1 + r2;
    cout << "Опір ланцюга: " << total << " Ом\n";

    cout << "\n=== Обчислення 2: сума внеску в банку «Альфа-Омега» (3% річних) ===\n";
    Deposit dep;
    dep.initial = readPositive("Первинний внесок (грн.) > ");
    dep.rate = 0.03;
    dep.years = RECALCULATIONS;

    double result = depositAfter(dep.initial, dep.rate, dep.years);
    cout << "Сума внеску після " << dep.years << "-х перерахунків: " << result << " грн.\n";

    return 0;
}
