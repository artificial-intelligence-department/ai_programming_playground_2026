#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;
 
int main() {
    // Критерій 2: змінна типу float зберігає параметр a, що має дробову частину
    float a = 16.5f;
    // Критерій 3: змінні типу double забезпечують високу точність обчислень
    double b = 3.4, x = 0.61;
 
    double c = (b * x * x - a) / (exp(a * x) - 1);
    // Критерій 14: математичні операції та функції tan, pow, sqrt, exp обчислюють значення виразу
    double t = tan(pow(x + b, 2));
    double S = (pow(x, 3) * t * t + a) / sqrt(x + b) * c;
 
    cout << fixed << setprecision(6);
    cout << "Вхідні дані: a = " << a << ", b = " << b << ", x = " << x << endl;
    cout << "c = " << c << endl;
    cout << "S = " << S << endl;
    return 0;
}