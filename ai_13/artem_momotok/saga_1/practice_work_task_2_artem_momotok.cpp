#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// Вимога: функція з параметрами та аргументами. Параметри a, b, x передаються у функцію, яка повертає значення y.
double calculate(double a, double b, double x) {

    // Вимога: умовний оператор та розгалуження. Перевіряється рівність знаменника нулю, щоб уникнути ділення на нуль.
    if (fabs(a - 0.5) < 0.000001) {
        cout << "На нуль ділити не можна" << endl;
        return 0;
    }
    else {
        return ((4 * a * x * x + 37 * x + b) / (a - 0.5) );
    }
}

int main () {
    double ha = 0.5, hx = 0.2, b = 1.2;

    cout << setprecision(2) << fixed;

    // Вимога: цикл for. Зовнішній цикл перебирає значення a від 1 до 2 з кроком ha, внутрішній - x від 0 до 1 з кроком hx.
    for (double a = 1; a <=2 + 0.000001; a+=ha) {
        for (double x = 0; x <= 1 + 0.000001; x+=hx) {
            
            cout << "a = " << a << ", x = " << x << ", b = " << b << ", y = " << calculate(a, b, x) << endl;
        }
    }

return 0;
}