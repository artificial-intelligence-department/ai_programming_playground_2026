/*
Завдання 4
Кузовніков В'ячеслав
Ші - 13
Варіант 2
*/

#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {

    // Цілочисельна константа (const int)
    const int SIZE = 17;

    // Одновимірний масив використаний для зберігання послідовності обчислених значень функції y
    double yValues[SIZE];

    double x = -4.0;
    double step = 0.5;

    // Вказівники
    double* ptr = yValues;

    
    for (int i = 0; i < SIZE; i++) {
        *(ptr + i) = 2.0 * pow(x, 2) - 5.0 * x - 8.0;
        x += step;
    }

    cout << "Таблиця значень функції y = 2x^2 - 5x - 8\n";
    cout << "   x   |    y   \n";

    x = -4.0;
    for (int i = 0; i < SIZE; i++) {
        cout << setw(6) << fixed << setprecision(1) << x << " | "
             << setw(7) << setprecision(2) << yValues[i] << endl;
        x += step;
    }

    return 0;
}