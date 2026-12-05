#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    const double a = 0.5, b = 2.9, x = 0.3;
    const double alpha = (pow(a, x)
        + pow(b, -x) * sin(a - b))
        / sqrt(abs(a - b));
    const double beta = a * exp(-sqrt(a))
        * cos(b * x / a);

    cout << fixed << setprecision(10);
    cout << "a = " << a << ", b = " << b << ", x = " << x << '\n';
    cout << "alpha = " << alpha << '\n';
    cout << "beta = " << beta << '\n';
    return 0;
}
