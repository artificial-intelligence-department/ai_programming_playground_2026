/*
Завдання 2
Кузовніков В'ячеслав
Ші - 13
Варіант 15
*/

#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {

    double x = 1.0, hx = 0.5;
    double a = -0.3, ha = 0.2;
    double z = 0.0;

    // Двовимірний масив використаний для збереження таблиці обчислених значень 
    double results[10][3];
    int row = 0;

    // Цикл while використаний для табулювання функції
    while (x <= 4.0001) {
        
        // оператор  continue та break 
        if (x - 1.5 < 0) {
            cout << "x = " << x << ", a = " << a << " -> z не існує (від'ємне число під коренем)" << endl;
            x += hx;
            a += ha;
            continue;
        }

        if (fabs(x - 2.0) < 1e-6 || row >= 10) {
            cout << "Зупинка циклу: ділення на нуль або заповнення масиву." << endl;
            break;
        }

        z = (sqrt(x - 1.5) + pow(x, a)) / cbrt(x - 2.0);

        results[row][0] = x;
        results[row][1] = a;
        results[row][2] = z;
        row++;

        x += hx;
        a += ha;
    }

    cout << "\nТаблиця значень функції z:\n";
    cout << "   x   |   a   |     z\n";
    int k = 0;
    while (k < row) {
        cout << setw(6) << results[k][0] << " | "
             << setw(5) << results[k][1] << " | "
             << setw(8) << setprecision(4) << results[k][2] << endl;
        k++;
    }

    return 0;
}