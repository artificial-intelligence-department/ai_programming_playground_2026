#include <iostream>
#include <cmath>

using namespace std;

int main() {

    double l;
    double S;
    double V;

    // 3. В коді використана дійсна змінна подвійної точності (double):
    const double h = 6.88;
    const double R = 5.2;
    const double r = 2.0;

    const double PI = 3.14159265358979;

    // 14. В коді використано математичні операції та функції:
    // sqrt (корінь) і pow (степінь) потрібні для формул твірної та площі
    l = sqrt((pow(h, 2) + (R - r)));

    S = PI * (R + r) * l + PI * pow(R, 2) + PI * pow(r, 2);

    V = PI / 3.0 * (R * R + r * r + R * r) * h;

    cout << " S = " << S << endl;
    cout << " V = " << V << endl;

    return 0;
}