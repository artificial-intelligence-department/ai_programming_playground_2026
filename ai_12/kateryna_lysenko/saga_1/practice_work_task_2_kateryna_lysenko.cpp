#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// 13. Параметри x та y передаються у функцію, щоб обчислити z для будь-якої пари значень
double computeZ(double x, double y) {
    // 5. Умовний оператор вибирає потрібну гілку формули залежно від співвідношення x та y
    if (x > y) {
        return x * x / pow(x - 5, 3);
    }
    return pow(x - 2, 3) / (y * pow(x - 5, 4));
}

int main() {
    double table[5][8];

    // 10. Вкладені цикли for перебирають усі значення x та y із заданим кроком
    for (int i = 0; i < 5; i++) {
        double x = 1 + 2 * i;
        for (int j = 0; j < 8; j++) {
            double y = -4 + j;
            if (x == 5) {
                table[i][j] = NAN;
            } else {
                table[i][j] = computeZ(x, y);
            }
        }
    }

    cout << fixed << setprecision(4);
    cout << setw(6) << "x" << setw(6) << "y" << setw(16) << "z" << endl;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 8; j++) {
            cout << setw(6) << 1 + 2 * i << setw(6) << -4 + j;
            if (isnan(table[i][j])) {
                cout << "    не визначено" << endl;
            } else {
                cout << setw(16) << table[i][j] << endl;
            }
        }
    }
    return 0;
}