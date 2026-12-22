
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    float x, z; // Критерій 2: дійсна змінна з із неподвійною точністю 
    float hx = 0.5;
    float a = 2.4;

    cout << "   x       z" << endl;
    cout << "----------------" << endl;

    for (x = -3; x <= 3; x += hx) { // Критерій 10: for цикл

        if (abs(x + 1) < 0.000001) { // Критерій 5: умовний оператор
            cout << fixed << setprecision(1)
                 << setw(5) << x << "   Undefined" << endl;
        }
        else {
            z = (cos(x) - 1) / (x + 1);

            cout << fixed << setprecision(1)
                 << setw(5) << x << "   "
                 << setprecision(4)
                 << z << endl;
        }
    }

    return 0;
}