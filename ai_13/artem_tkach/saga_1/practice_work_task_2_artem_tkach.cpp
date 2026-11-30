#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// параметри й аргументи: result передається за посиланням
bool calcFunction(double x, double y, double a, double& result) {
    double dist = x * x + y * y;
    double radius = a * a;
    // умовний оператор: вибір формули
    if (dist <= radius) {
        if (fabs(x) < 0.000000001) {
            return false;
        }
        result = x / (15 * x * x);
    } else {
        result = x * x + exp(x);
    }
    return true;
}

int main() {
    const int steps = 12;
    double xStart = -3;
    double h = 0.5;
    double a = 5.3;
    double y = 1.1;
    cout << "Розрахункова робота, завдання 2, варіант 6" << endl;
    cout << "a = " << a << ", y = " << y << ", крок h = " << h << endl;
    // for: кількість кроків відома
    for (int i = 0; i <= steps; i++) {
        double x = xStart + i * h;
        double fx = 0;
        bool defined = calcFunction(x, y, a, fx);
        cout << fixed << setprecision(2);
        if (defined) {
            cout << "x = " << x << "   y = " << setprecision(4) << fx << endl;
        } else {
            cout << "x = " << x << "   y не визначено (ділення на нуль)" << endl;
        }
    }
    return 0;
}
