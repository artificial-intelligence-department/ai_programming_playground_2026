#include <iostream>
#include <cmath>
using namespace::std;
int main () {
    // Критерій 4 цілочисельна константа - для задання розмірів масиву
    const int rows = 3;
    const int cols = 5;
    const double hx = 0.9;
    const double hy = 1;
    const double a = 1.7;
    const double b = 2.3;
    double x[rows]; // Критерій 6 одновимірний масив - для збереження значень які приймає x
    double y[cols];
    double z[rows][cols]; // Критерій 7 двовимірний масив - для збереження результатів виразів
    // Критерій 10 for цикл - для заповнення масивів відповідними значеннями
    for (int i = 0; i < rows; i++) {
        x[i] = -1 + i * hx; 
    }
    for (int i = 0; i < cols; i++) {
        y[i] = -2 + i * hy; 
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (x[i] * y[j] > 0) {
                z[i][j] = log(sqrt(a * pow(x[i], 2) + b * pow(y[j], 3)));
            }
            else if (x[i] * y[j] <= 0) {
                z[i][j] = pow(a, x[i]) + pow(b, y[j]);
            }
        }
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << "x = " << x[i] << " y = " << y[j] << " z = " << z[i][j] << endl;
        }
    }
    return 0;
}