#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main()
{
    // Критерій: змінні типу double для вхідних даних і результатів
    double m = 2.1;
    double t = 1.02;
    double c = -1.0;

    // Критерій: математичні операції та функції бібліотеки cmath
    double P = cbrt(m * tan(t) + fabs(c * sin(t)));
    double K = pow(cos(t), 2) - m / cbrt(fabs(m * m - t * t));

    cout << "m = " << m << ", t = " << t << ", c = " << c << endl;
    cout << fixed << setprecision(4);
    cout << "P = " << P << endl;
    cout << "K = " << K << endl;

    return 0;
}
