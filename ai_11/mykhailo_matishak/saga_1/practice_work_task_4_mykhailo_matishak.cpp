#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// Критерій 12: рекурсивна функція
double seriesRec(int n)
{
    if (n == 0)
        return 0;
    int k = n - 1;
    double term = 1.0 / (2 * k + 1);
    if (k % 2 == 1)
        term = -term;
    return seriesRec(n - 1) + term;
}

int main()
{
    double pi4 = M_PI / 4;
    int n;

    cout << "Завдання 4. Часткова сума ряду 1 - 1/3 + 1/5 - 1/7 + ... (варіант 22)" << endl;

    do
    {
        cout << "Введіть кількість членів ряду (від 1 до 10000) > ";
        cin >> n;
    } while (n < 1 || n > 10000);

    double sum = seriesRec(n);

    cout << fixed << setprecision(8);
    cout << "Сума " << n << " членів ряду = " << sum << endl;
    cout << "pi/4                  = " << pi4 << endl;
    cout << "Різниця               = " << fabs(sum - pi4) << endl << endl;

    int steps[6] = {1, 10, 100, 1000, 10000, 100000};

    cout << "Як сума наближається до pi/4:" << endl;
    for (int i = 0; i < 6; i++)
    {
        double s = 0;
        for (int k = 0; k < steps[i]; k++)
        {
            if (k % 2 == 0)
            {
                s += 1.0 / (2 * k + 1);
                // Критерій 11: оператори continue і break
                continue;
            }
            s -= 1.0 / (2 * k + 1);
        }
        cout << "n = " << setw(6) << steps[i] << "   сума = " << s << "   різниця = " << fabs(s - pi4) << endl;
    }

    double s = 0;
    int k = 0;
    while (true)
    {
        if (k % 2 == 0)
            s += 1.0 / (2 * k + 1);
        else
            s -= 1.0 / (2 * k + 1);
        k++;
        if (fabs(s - pi4) < 0.001)
            break;
    }
    cout << endl << "Різниця стає меншою за 0.001 при n = " << k << endl;

    return 0;
}
