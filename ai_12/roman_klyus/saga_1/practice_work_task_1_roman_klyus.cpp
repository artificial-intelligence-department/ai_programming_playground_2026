#include <iostream>
#include <cmath>

using namespace std;

int main() {
    const double pi = acos(-1.0);
    double x = 1.45, y = -1.22, z = 3.5;

    double b = 1 + z * z / (3 + z * z / 5);
    double a = 2 * cos(x - pi / 6) * b / (1.0 / 2 + sin(y) * sin(y));

    cout << "b = " << b << endl;
    cout << "a = " << a << endl;
}