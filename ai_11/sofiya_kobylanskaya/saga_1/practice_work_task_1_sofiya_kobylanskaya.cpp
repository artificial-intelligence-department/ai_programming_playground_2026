#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    // Критерій 3: використання змінних типу double для збереження дійсних чисел подвійної точності.
    double x = 1.82;
    double y = 18.5;
    double z = -3.4;
    double a;
    double b;

    // Критерій 14: використання математичних операцій та функцій pow, abs і cbrt для обчислення виразів.
    a = abs(pow(x, y / x) - cbrt(y / x));
    b = (x - y) * ((y - z / (y - x)) / (1 + pow(y - x, 2)));
    cout << "\u03B3 = " << a << endl;
    cout << "\u03C6 = " << b << endl;

    return 0;
}