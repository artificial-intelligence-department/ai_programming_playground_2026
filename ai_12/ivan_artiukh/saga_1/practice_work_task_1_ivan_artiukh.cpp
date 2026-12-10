// Варіант 9
#include <cmath>
#include <iostream>

using namespace std;

int main() {
    long double a = 0.7l;
    long double b = 0.05l;
    long double x = 0.43l;

    // 14. Математичні операції та математичні функції - обчислення R та S
    long double R = pow(x, 2) * (x + 1) / b - pow(sin(x - a), 2);
    long double S = fabs(cos(pow(x + b, 3))) + sqrt(x * b / a);

    cout << "R: " << R << endl;
    cout << "S: " << S << endl;

    return 0;
}
