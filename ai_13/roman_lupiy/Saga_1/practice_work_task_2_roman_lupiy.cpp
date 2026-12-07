#include <iostream>
#include <cmath>
using namespace std;

double f(double x, double a) {
    // Критерій 5: умовні оператори та розгалуження, вибір формули за x
    if (x > 2) {
        return cos(a * x + 2);
    }
    return tan(fabs(x - 2 * a));
}

int main() {
    double x = 0.5;
    double a = 0.1;
    double hx = 0.2;
    double ha = 0.3;

    cout << "x\ta\ty" << endl;

    // Критерій 9: while цикл, x і a змінюються одночасно, доки x не дійде до 3.1
    while (x <= 3.1 + 1e-9) {
        cout << x << "\t" << a << "\t" << f(x, a) << endl;
        x += hx;
        a += ha;
    }
    return 0;
}
