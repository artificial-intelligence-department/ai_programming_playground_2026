#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    double r, h;
    cin >> r >> h;

    const double PI = 3.14159265358979323846;
    double ans = (2.0 * PI * r * r * h) / (r + h);

    cout << fixed << setprecision(6) << ans;

    return 0;
}