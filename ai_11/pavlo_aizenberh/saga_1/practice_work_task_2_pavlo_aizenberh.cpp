#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    // Вимога 3: змінні подвійної точності
    double x, y, z;
    double hx = 0.5;

    // Вимога 10: цикл for для перебору значень x
    for (x = -2.5; x <= 2; x += hx) {

        // Вимога 14: математичні функції для обчислення z
        z = abs(x) + pow(x, 2);

        // Вимога 5: розгалуження для перевірки ділення на нуль
        if (x == -2) {
            cout << "x = " << x << ": Undefined" << endl;

            // Вимога 11: пропуск поточної ітерації циклу
            continue;
        }
        else {
            // Вимога 14: математичні операції та функції
            y = z * pow(sin(2 + x), 2) / (2 + x);
        }

        // Вимога 15: виведення результатів обчислення
        cout << fixed << setprecision(4);
        cout << "x = " << x << "\ty = " << y << endl;
    }

    return 0;
}