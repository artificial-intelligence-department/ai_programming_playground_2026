#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// Критерій 13: функція з параметрами
double calcY(double x, double a, float b)
{
    if (x < b)
        return sin(fabs(a * x + pow(b, a)));
    else
        return cos(fabs(a * x - pow(b, a)));
}

int main()
{
    // Критерій 2: дійсна змінна з одинарною точністю
    float b = 1.5;
    // Критерій 7: двовимірний масив
    double y[20][20];
    int nx = 0, na = 0;

    while (0.5 + nx * 0.21 <= 3.1 + 1e-9)
        nx++;
    while (-0.1 - na * 0.1 >= -1.4 - 1e-9)
        na++;

    for (int i = 0; i < na; i++)
    {
        double a = -0.1 - i * 0.1;
        for (int j = 0; j < nx; j++)
        {
            double x = 0.5 + j * 0.21;
            y[i][j] = calcY(x, a, b);
        }
    }

    cout << "Завдання 2. Розгалужений алгоритм (варіант 9), b = " << b << endl;
    cout << "Рядки - значення a, стовпці - значення x" << endl << endl;

    cout << fixed << setprecision(2) << "  a \\ x";
    for (int j = 0; j < nx; j++)
        cout << setw(7) << 0.5 + j * 0.21;
    cout << endl;

    for (int i = 0; i < na; i++)
    {
        cout << setw(7) << setprecision(1) << -0.1 - i * 0.1 << setprecision(3);
        for (int j = 0; j < nx; j++)
            cout << setw(7) << y[i][j];
        cout << endl;
    }

    cout << endl << "Всього обчислено значень: " << na * nx << endl;

    return 0;
}
