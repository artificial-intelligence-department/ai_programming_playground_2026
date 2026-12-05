#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    // Критерій 2: дійсна змінна (float) для збереження параметра a та кроку зміни x
    float a = 2.4;
    float hx = 0.5;
    double x = -3.0;

    cout << "a = " << a << ", hx = " << hx << endl << endl;
    cout << "  x\t   z" << endl;

    // Критерій 9: цикл while для покрокового обчислення функції на відрізку [-3, 3]
    while (x <= 3.0) {
        cout << fixed << setprecision(1) << setw(4) << x << "\t";
        // Критерій 5: умовний оператор if-else для перевірки ділення на нуль при x = -1
        if (x + 1.0 == 0.0) {
            cout << "не визначено (ділення на 0)" << endl;
        } else {
            double z = (pow(a, x) * log(fabs(x + pow(2.0, 3)))) / (x + 1.0);
            cout << setprecision(4) << setw(7) << z << endl;
        }
        x += hx;
    }

    return 0;
}