#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    double hx = 0.5;
    double ha = 0.2;
    double x = 1;
    double a = -0.3;
    double z;

    cout << fixed << setprecision(4);

    // цикл for — для перебору значень x від 1 до 4 з кроком hx, a змінюється одночасно з x
    for (; x <= 4; x += hx, a += ha) {
        // умовні оператори та розгалуження — щоб не обчислювати z там, де вираз не визначений
        if (x - 2 == 0) {
            cout << "x = " << x << ", a = " << a << ": знаменник = 0, пропуск кроку" << endl;
            continue;
        }
        if (x - 1.5 + pow(x, a) < 0) {
            cout << "x = " << x << ", a = " << a << ": корінь квадратний з від'ємного числа не береться" << endl;
            continue;
        }
        z = sqrt(x - 1.5 + pow(x, a)) / cbrt(x - 2);
        cout << "x = " << x << ", a = " << a << ", z = " << z << endl;
    }

    return 0;
}