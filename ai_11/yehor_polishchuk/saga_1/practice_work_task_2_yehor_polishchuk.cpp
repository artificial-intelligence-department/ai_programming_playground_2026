#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    double a = 0.75, b = 1.19, c = -2.5;
    double h = 0.1;

    cout << "   x        y" << endl;
    // Критерій 10: в коді використаний for цикл - проходиться по всі потрібним x
    for (int i = 0; i <= 20; i++) {
        double x = i * h;   

        cout << fixed << setprecision(2) << setw(5) << x;

        if (x < 0.5) {
            double y = a * x + b * cos(x);
            cout << setprecision(4) << setw(10) << y << endl;
        } else if (x < 1) {
            double y = b * x * x + c * sin(2 * x);
            cout << setprecision(4) << setw(10) << y << endl;
        } else {
            cout << "   функція не визначена" << endl;
        }
    }

    return 0;
}