#include <iostream>
#include <cmath>
using namespace std;

int main() {
    double a, z;

    //Критерій 15: введення задає початкове a, а виведення показує результати
    cout << "Введіть a > -0.5: ";
    cin >> a;

    //Критерій 5: умовні оператори перевіряють допустимість значень
    if (a <= -0.5) {
        cout << "Недопустиме значення a" << endl;
        return 0;
    }

    //Критерій 10: цикл for змінює x та a із заданими кроками
    for (double x = 1; x <= 4; x += 0.5, a += 0.2) {
        cout << "x = " << x << ", a = " << a;

        if (x < 1.5 || x == 2) {
            cout << ", z не визначено" << endl;
        } else {
            z = (sqrt(x - 1.5) + pow(x, a)) / cbrt(x - 2);
            cout << ", z = " << z << endl;
        }
    }
    return 0;
}