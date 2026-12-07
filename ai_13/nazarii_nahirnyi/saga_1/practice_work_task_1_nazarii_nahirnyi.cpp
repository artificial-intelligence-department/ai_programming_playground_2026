#include <iostream>
#include <cmath>
using namespace std;

int main() {
    cout.setf(ios::fixed);
    cout.precision(8);
    double x = 1.25;
    double y = 0.93;
    double a = (1 - y) * (pow(x + y, 2) / pow(x + 4, 3)) / (exp(-(x - 2)) + (pow(x, 3) + 4));
    double b = (1 + cos(y - 2)) / (pow(x, 4.0 / 2) + pow(sin(y - 2), 2));
    double p = a / b;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "p = " << p << endl;
    return 0;
}
