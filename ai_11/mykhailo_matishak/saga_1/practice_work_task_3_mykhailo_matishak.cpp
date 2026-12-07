#include <iostream>
#include <iomanip>

using namespace std;

// Критерій 16: власна структура даних
struct Circuit
{
    double r1, r2, total;
};

// Критерій 17: вказівник на структуру
void calcParallel(Circuit *c)
{
    c->total = c->r1 * c->r2 / (c->r1 + c->r2);
}

double cubeVolume(double edge)
{
    return edge * edge * edge;
}

double readPositive()
{
    double value;
    // Критерій 8: цикл do while
    do
    {
        cin >> value;
        if (value <= 0)
            cout << "Значення має бути більше 0, введіть ще раз > ";
    } while (value <= 0);
    return value;
}

int main()
{
    cout << "Обчислення об'єму куба." << endl;
    cout << "Введіть довжину ребра (см) і натисніть клавішу <Enter>" << endl;
    cout << "> ";
    double edge = readPositive();

    cout << fixed << setprecision(2);
    cout << "Об'єм куба: " << cubeVolume(edge) << " куб.см." << endl << endl;

    Circuit c;
    cout << "Обчислення опору електричного ланцюга" << endl;
    cout << "при паралельному з'єднанні елементів." << endl;
    cout << "Введіть початкові дані:" << endl;
    cout << "Величина першого опору (Ом) > ";
    c.r1 = readPositive();
    cout << "Величина другого опору (Ом) > ";
    c.r2 = readPositive();

    calcParallel(&c);
    cout << "Опір ланцюга: " << c.total << " Ом" << endl;

    return 0;
}
