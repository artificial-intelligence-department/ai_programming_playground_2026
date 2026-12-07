#include <iostream>
#include <iomanip>
// Вимога 14: математичні функції - бібліотека з sin, cos, pow, fabs
#include <cmath>
using namespace std;

int main() {
    // Вимога 3: дійсні змінні подвійної точності (double) - параметр b, крок hx та результат y
    double b = 2.0;
    double hx = 0.1;
    double y;

    // Вимога 7: двовимірний масив - таблиця для збереження обчислених значень y (5 значень a × 21 значення x)
    double yTable[5][21];

    cout << fixed << setprecision(4);

    int row = 0;
    // Вимога 10: цикл for - зовнішній цикл перебирає значення a від 1 до 5
    for (double a = 1.0; a <= 5.0; a++, row++)
    {
        double x = 1.0;
        int col = 0;

        // Вимога 9: цикл while - внутрішній цикл перебирає x від 1 до 3 з кроком hx
        // (1e-9 враховує похибку додавання дробових чисел, щоб x = 3 теж потрапило в таблицю)
        while (x <= 3.0 + 1e-9)
        {
            // Вимога 5: умовний оператор if/else - формула залежить від того, чи x < b
            if (x < b) {
                // Вимога 14: математичні функції - fabs, sin, pow
                y = sin(fabs(a * x + pow(b, a)));
            }
            else {
                y = cos(fabs(a * x - pow(b, a)));
            }

            yTable[row][col] = y;

            // Вимога 15: оператор виведення - значення a, x і y з таблиці
            cout << "a = " << a << "  | x = " << setw(4) << x << "  | y = " << yTable[row][col] << endl;

            x += hx;
            col++;
        }
    }

    return 0;
}
