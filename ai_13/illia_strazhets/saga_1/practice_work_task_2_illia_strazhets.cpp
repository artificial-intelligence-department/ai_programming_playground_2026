// Розрахункова робота SAGA 1. Завдання 2, варіант 5: табулювання функції з розгалуженням
// Автор: Illia Strazhets, група AI-13
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

const int N = 11;

double computeY(double x)
{
    // Критерій «умовні оператори та розгалуження»: формула для y обирається залежно від того, чи |x| <= 3
    if (fabs(x) <= 3.0)
    {
        return pow(sin(x + 0.4), 2) / (4.0 * x * x);
    }
    else
    {
        return pow(x, 4) + 2.0 * x * x * cos(x);
    }
}

int main()
{
    const double X_START = -5.0;
    const double H = 1.0;

    // Критерій «двовимірний масив»: таблиця, де кожен рядок — точка, стовпець 0 — x, стовпець 1 — y
    double table[N][2];
    int count = 0;

    cout << "Табулювання функції y(x) на [-5; 5] з кроком 1 (варіант 5).\n";

    for (int i = 0; i < N; i++)
    {
        double x = X_START + i * H;

        if (fabs(x) < 1e-9)
        {
            cout << "x = 0: функція не визначена (ділення на нуль), точку пропущено.\n";
            continue;
        }

        table[count][0] = x;
        table[count][1] = computeY(x);
        count++;
    }

    cout << "\n|    x    |        y         |\n";
    cout << "|---------|------------------|\n";
    for (int i = 0; i < count; i++)
    {
        cout << "| " << setw(7) << fixed << setprecision(1) << table[i][0]
             << " | " << setw(16) << setprecision(6) << table[i][1] << " |\n";
    }

    return 0;
}
