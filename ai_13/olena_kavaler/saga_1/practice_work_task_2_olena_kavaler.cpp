
#include <iostream>
#include <cmath>
using namespace std;

int main() {
    cout << "x\tz\ty" << endl;
    // Вимога 10: цикл for, бо відомо, скільки разів повторювати (x від -2.5 до 2 з кроком 0.5)
    for (double x = -2.5; x <= 2; x = x + 0.5) {
        double z = fabs(x) + x * x;
        // Вимога 5: умовний оператор і розгалуження, щоб не ділити на нуль при x = -2
        if (2 + x == 0) {
            cout << x << "\t" << z << "\tфункція не визначена" << endl;
        } else {
            double y = z * sin(pow(2 + x, 2)) / (2 + x);
            cout << x << "\t" << z << "\t" << y << endl;
        }
    }
    return 0;
}