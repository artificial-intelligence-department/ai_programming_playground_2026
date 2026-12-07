// variant 5

#include <iostream>
#include <cmath>

using namespace std;

int main() {
    double a = -0.5, b = 1.7, t = 0.44;

    double y = exp(-b * t) * sin(a * t + b) - sqrt(abs(b * t + a));
    double s = b * sin(a * pow(t, 2) * cos(2 * t)) - 1;

    cout << "y = " << y << endl;
    cout << "s = " << s << endl;

    return 0;
}
