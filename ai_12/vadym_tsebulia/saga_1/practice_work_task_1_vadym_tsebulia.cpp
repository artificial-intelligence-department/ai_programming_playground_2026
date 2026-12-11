#include <iostream>
#include <cmath>
using namespace std;

const int PRECISION = 10; // Вимога 4: цілочисельна константа] кількість знаків після коми

// Вимога 13: функція з параметрами c = (b*x^2 - c) / (e^(ax) - 1)  =>  c*e^(ax) = b*x^2  =>  c = b*x^2 / e^(ax)
double computeC(double a, double b, double x){
    return b * pow(x, 2) / exp(a * x); // Вимога 14: математичні функції pow, exp
}

int main()
{
    double a = 16.5, b = 3.4, x = 0.61; // Вимога 3: double дробові дані з умови

    double c = computeC(a, b, x);
    double t = tan(pow(x + b, 2));
    double s = (pow(x, 3) * t * t + a) / sqrt(x + b) * c;

    float sFloat = s; // Вимога 2: float той самий результат, але лише ~7 точних цифр

    cout.precision(PRECISION);
    cout << fixed << "c = " << c << endl;
    cout << "S = " << s << endl;
    cout << "S (float) = " << sFloat << endl;
    return 0;
}