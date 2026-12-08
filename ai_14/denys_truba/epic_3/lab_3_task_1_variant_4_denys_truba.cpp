#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main()
{
    const double a = 0.1, b = 0.8;
    const int k = 10;
    const int N = 10;           // задане n
    const double eps = 0.0001;  // задана точність
    const double h = (b - a) / k;

    cout << "Обчислення функції" << endl;

    for (int i = 0; i <= k; i++)    // зовнішній цикл: зміна x
    {
        double x = a + i * h;

        // а) арифметичний цикл для заданого n
        double an = x * x / 2;      // a1
        double SN = an;
        for (int n = 1; n < N; n++)
        {
            an = -an * x * x * (2.0 * n * (2 * n - 1)) / ((2.0 * n + 2) * (2 * n + 1));
            SN += an;
        }

        // б) ітераційний цикл для заданої точності
        an = x * x / 2;
        double SE = an;
        int n = 1;
        while (fabs(an) >= eps)
        {
            an = -an * x * x * (2.0 * n * (2 * n - 1)) / ((2.0 * n + 2) * (2 * n + 1));
            SE += an;
            n++;
        }

        // точне значення
        double Y = x * atan(x) - log(sqrt(1 + x * x));

        cout << fixed << setprecision(6)
             << "X=" << x
             << "  SN=" << SN
             << "  SE=" << SE
             << "  Y=" << Y << endl;
    }
    return 0;
}