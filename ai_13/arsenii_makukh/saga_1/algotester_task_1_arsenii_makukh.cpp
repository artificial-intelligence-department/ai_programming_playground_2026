// Політ на Марс

#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    const int DIST = 225000000;

    int v;

    if (!(cin >> v) || v < 1 || v > 1000000000) {
        return 1;
    }

    float t = float(DIST) / v;

    cout << fixed << setprecision(6) << t << endl;

    return 0;
}
