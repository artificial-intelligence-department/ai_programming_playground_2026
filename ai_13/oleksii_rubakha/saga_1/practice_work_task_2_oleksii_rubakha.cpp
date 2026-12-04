#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    const double b = 1.5;
    const double hx = 0.21;
    const double ha = 0.1;
    const double EPS = 1e-9;

    int count = 0; // Критерій 1: цілочисельна змінна - лічильник обчислених значень функції

    cout << fixed << setprecision(4);

    // Критерій 10: цикл for - зовнішній перебирає a, внутрішній перебирає x
    for (double a = -0.1; a >= -1.4 - EPS; a -= ha) {
        cout << "a = " << a << endl;
        for (double x = 0.5; x <= 3.1 + EPS; x += hx) {
            double y;
            // Критерій 5: розгалуження if-else - вибір формули залежно від співвідношення x і b
            if (x < b) {
                y = sin(fabs(a * x + pow(b, a)));
            } else {
                y = cos(fabs(a * x - pow(b, a)));
            }
            cout << "  x = " << x << "  y = " << y << endl;
            count++;
        }
    }

    cout << "Усього обчислень: " << count << endl;
    return 0;
}