#include <iostream>
#include <cmath>
using namespace std;

int main(){
    // вимога 3: використана дійсна з подвійною точністю змінна (double)
    double a = 0.5;
    double b = 3.1;
    double x = 1.4;

    // вимога 14: використано математичні операції та математичні функції
    double alpha = sqrt(fabs((a * pow(x, 2) * sin(2 * x)) + (exp(-2 * x) * (x + b))));
    double w = (1 / (pow(cos(pow(x, 3)), 2))) - (x / cbrt(pow(a, 2) + pow(b, 2)));

    //вимога 15: використано оператори виведення та введення даних (cout, cin)
    cout << "a: " << alpha << endl;
    cout << "w: " << w << endl;

    return 0;
}