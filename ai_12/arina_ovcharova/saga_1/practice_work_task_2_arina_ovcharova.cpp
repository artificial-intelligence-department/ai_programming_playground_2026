#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    const double X_START = 0.5, X_END = 3.1, X_STEP = 0.2;
    const double A_START = 0.1, A_STEP = 0.3;
    const double EPS = 1e-9;

    int steps = (int)round((X_END - X_START) / X_STEP);

    cout << fixed << setprecision(4);
    cout << "   i |      x |      a |          y | гілка" << endl;
    cout << "-----+--------+--------+------------+-------------" << endl;

    int i = 0;
    // Критерій: цикл do while - x і a змінюються одночасно, тіло виконується хоча б один раз для першої точки x = 0,5
    do {
        double x = X_START + i * X_STEP;
        double a = A_START + i * A_STEP;
        cout << setw(4) << i + 1 << " | " << setw(6) << x << " | " << setw(6) << a << " | ";
        // Критерій: умовні оператори та розгалуження - вибір формули залежно від x і перевірка, чи існує тангенс
        if (x > 2) {
            double y = cos(a * x + 2);
            cout << setw(10) << y << " | cos(ax + 2)" << endl;
        } else {
            double arg = fabs(x - 2 * a);
            if (fabs(cos(arg)) < EPS) {
                cout << "  не існує | tg|x - 2a|" << endl;
            } else {
                double y = tan(arg);
                cout << setw(10) << y << " | tg|x - 2a|" << endl;
            }
        }
        i++;
    } while (i <= steps);
    return 0;
}
