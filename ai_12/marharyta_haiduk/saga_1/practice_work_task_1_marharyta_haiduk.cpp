#include <iostream>
#include <cmath>
using namespace std;
int main() {
    double x = 1.23; 
    double y = 0.79;
    double x2 = x * x;
    double root = pow(x2, 1.0 / 3); // 14. в коді використано математичні операції та математичні функції: pow, fabs і tan обчислюють степінь, корінь, модуль і тангенс, а також використано множення, ділення й додавання
    double fraction = fabs(x2 / (y + root));
    double value = pow(y, 3) + fraction;
    double a = y + x / value;
    double tg = tan(x / 2);
    double b = 1 + tg * tg;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    return 0;
}