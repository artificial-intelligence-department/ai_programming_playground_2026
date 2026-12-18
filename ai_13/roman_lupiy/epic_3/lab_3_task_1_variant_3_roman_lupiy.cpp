#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main()
{
    const int N = 10;
    const int K = 10;
    const double eps = 0.0001;
    const double a = 0.1, b = 1.0;
    double h = (b - a) / K;

    cout << "Обчислення функції y = sin(x)" << endl;
    for (int i = 0; i <= K; i++)          // зовнішній цикл: зміна x
    {
        double x = a + i * h;

        // а) для заданого n (арифметичний цикл)
        double t = x, SN = x;
        for (int n = 0; n < N; n++)
        {
            t = -t * x * x / ((2 * n + 2) * (2 * n + 3));
            SN += t;
        }

        // б) для заданої точності (ітераційний цикл)
        t = x;
        double SE = x;
        int n = 0;
        while (fabs(t) >= eps)
        {
            t = -t * x * x / ((2 * n + 2) * (2 * n + 3));
            SE += t;
            n++;
        }

        double Y = sin(x);                // точне значення
        cout << fixed << setprecision(6)
             << "X=" << x << "  SN=" << SN
             << "  SE=" << SE << "  Y=" << Y << endl;
    }
    return 0;
}