#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>

using namespace std;

bool readPositive(const char* prompt, double& value) {
    do {
        cout << prompt;
        if (cin >> value) {
            if (isfinite(value) && value > 0.0) {
                return true;
            }
        } else {
            if (cin.eof()) {
                return false;
            }
            cin.clear();
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error: enter a finite positive number.\n";
    } while (true);
}

int main() {
    double r1 = 0.0, r2 = 0.0, radius = 0.0, height = 0.0;
    cout << fixed << setprecision(2);
    cout << "Calculation 1: parallel resistance\n";
    if (!readPositive("R1 (ohm): ", r1)
        || !readPositive("R2 (ohm): ", r2)) {
        cerr << "Input ended before all values were read.\n";
        return 1;
    }
    const double low = min(r1, r2), high = max(r1, r2);
    const double resistance = low / (1.0 + low / high);
    cout << "Resistance = " << resistance << " ohm\n";

    cout << "\nCalculation 2: cone volume\n";
    if (!readPositive("Cone radius: ", radius)
        || !readPositive("Cone height: ", height)) {
        cerr << "Input ended before all values were read.\n";
        return 1;
    }
    const double pi = acos(-1.0);
    const double volume = (pi / 3.0) * radius * radius * height;
    if (!isfinite(volume)) {
        cerr << "Error: cone volume is outside the double range.\n";
        return 1;
    }
    cout << "Cone volume = " << volume << " cubic units\n";
    return 0;
}
