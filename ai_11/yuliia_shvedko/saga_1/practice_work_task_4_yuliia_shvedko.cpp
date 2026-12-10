#include <iostream>
using namespace std;

double f(double x) {
    return x * x;
}

//використано параметри та аргументи функції для передання меж інтегрування та кількості трапецій
double t(double a, double b, int n) {
    double h = (b - a)/n;
    double sum = 0.5 * (f(a) + f(b));

    for(int i = 1; i < n; i++) {
        double x = a + i * h;
        sum += f(x);
    }

    return sum * h;
}

int main() {
    double a, b;
    //використано цілочисельну змінну для задання кількості трапецій
    int n;
    cout << "Введіть межі інтегрування функції: ";
    cin >> a >> b;
    if(cin.fail()) {
        cout << "Введено некоректні межі!" << endl;
        return 0;
    }
    cout << "На скільки трапецій розбити функцію(чим більше число, тим вища точність): ";
    cin >> n;
    if(cin.fail() || n < 1) {
        cout << "Кількість трапецій має бути цілим додатнім числом!" << endl;
        return 0;
    }

    double r = t(a, b, n);
    cout << "Наближене значення інтеграла: " << r << endl;
    cout << "(Наведено приклад обчислення для функції y = x^2)" << endl;
    return 0;
}