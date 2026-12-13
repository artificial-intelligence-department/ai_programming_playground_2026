#include <iostream>
#include <cmath>

using namespace std;

int main() {
    const double a = 1.0, b = 2.0;
    double z;

    for (double x = 1.0; x < 2.01; x += 0.1) {
        for (double y = 1.0; y < 2.01; y += 0.2) {
            // Критерій 5: умовні оператори та розгалуження (вибір формули розрахунку z залежно від суми x + y)
            if (x + y <= 1.0) {
                z = pow(a, x) + pow(b, y);
            } else {
                z = a * x * x + log(b * x * y);
            }
            
            printf("z(%.1f, %.1f) = %g\t", x, y, z); 
        }
        cout << endl;
    }

    return 0;
}