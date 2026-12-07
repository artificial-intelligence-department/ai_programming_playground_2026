// Варіант 14 
#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

const double PI = 3.14159265;

double readPositive(const char *prompt)
{
    double value;
    cout << prompt;
    while (!(cin >> value) || value <= 0) // повторюємо  запит, поки не відбудеться коректний ввід (9)
    {
        cout << "Помилка. Введіть число більше нуля." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << prompt;
    }
    return value;
}

void cylinder()
{
    cout << "Обчислення площі поверхні циліндра." << endl;
    cout << "Введіть початкові дані:" << endl;

    double r = readPositive("Радіус підстави (см)  ");
    double h = readPositive("Висота циліндра (см)  ");

    double s = 2 * PI * r * (r + h);

    cout << fixed << setprecision(2);
    cout << "Площа поверхні циліндра: " << s << " кв.см." << endl;
}


void resistors()
{
    cout << "Обчислення опору ланцюга з двох паралельно сполучених резисторів." << endl;
    cout << "Введіть початкові дані:" << endl;

    double r1 = readPositive("Опір першого резистора (Ом) > ");
    double r2 = readPositive("Опір другого резистора (Ом) > ");

    double r = (r1 * r2) / (r1 + r2);

    cout << fixed << setprecision(2);
    cout << "Опір ланцюга: " << r << " Ом." << endl;
}

int main()
{
    cylinder();
    cout << endl;
    resistors();

    return 0;
}