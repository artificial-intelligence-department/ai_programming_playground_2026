#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    const double a = 2.4;
    const double start = -3.0, step = 0.5;
    const int POINTS = 13;
    cout << "x          z\n";
    cout << fixed << setprecision(6);

    for (int i = 0; i < POINTS; ++i) {
        const double x = start + i * step;
        cout << setw(9) << x << "  ";
        if (x == -1.0) {
            cout << "undefined (division by zero)\n";
            continue;
        }
        const double z = pow(a, x)
            * log(abs(x + pow(2.0, 3.0))) / (x + 1.0);
        cout << z << '\n';
    }
    return 0;
}
