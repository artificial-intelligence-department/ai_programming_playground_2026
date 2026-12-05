#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
 
// Критерій 13: функція приймає параметри x, a, b, а у main їй передаються відповідні аргументи
double calcY(double x, double a, double b) {
    // Критерій 5: умовний оператор вибирає формулу залежно від умови |x| < a/b
    if (fabs(x) < a / b) {
        return sin(fabs(a * x + b));
    }
    return cos(fabs(a * x - b));
}
 
int main() {
    double a = 5, b = 3, h = 0.1;
    double x = 1.0;
 
    cout << fixed << setprecision(4);
    cout << "Таблиця значень функції y(x) на відрізку [1; 2] з кроком 0.1" << endl;
    cout << "   x        y" << endl;
    // Критерій 9: цикл while повторює обчислення, поки x не вийде за межу відрізка
    while (x <= 2.0 + 1e-9) {
        cout << setw(5) << setprecision(1) << x << "  " << setprecision(4) << setw(8) << calcY(x, a, b) << endl;
        x += h;
    }
    return 0;
}