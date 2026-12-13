// Завдання 3, варіант 3
#include <iostream>
#include <iomanip>
using namespace std;


double power(double num, int n)
{
    if (n == 0)
        return 1;
    return num * power(num, n - 1);
}


double input(const char *text)
{
    double num;
    do
    {
        cout << text;
        cin >> num; 
        if (num <= 0)
            cout << "Число має бути більше 0!" << endl;
    } while (num <= 0);
    return num;
}


int main()
{
    cout << fixed << setprecision(2);


    cout << "Обчислення об'єму куба." << endl;
    float edge = input("Введіть довжину ребра (см) і натисніть клавішу <Enter>\n> "); 
    cout << "Об'єм куба: " << power(edge, 3) << " куб.см." << endl;


    cout << endl << "Обчислення площі трапеції." << endl;
    double a = input("Основа a (см) > ");
    double b = input("Основа b (см) > ");
    double h = input("Висота h (см) > ");
    cout << "Площа трапеції: " << (a + b) / 2 * h << " кв.см." << endl;


    return 0;
}
