#include <iostream>

using namespace std;

int main() {
    double eps = 1e-9;
// [Критерій 3] Дійсна змінна з подвійною точністю: задає похибку при роботі з дійсними числами.
    for (double a = 2.0; a <= 10.0 + eps; a += 1.0) {
        for (double x = 1.0; x <= 8.0 + eps; x += 0.5) {
            double y;

            if (a > x) {
                y = a * a + x;
            } else if (a == x) {
                y = a * a;
            } else {
                y = a * a - x;
            }

            cout << "a = " << a << ", x = " << x << ", y = " << y << '\n';
        }
    }

    return 0;
}