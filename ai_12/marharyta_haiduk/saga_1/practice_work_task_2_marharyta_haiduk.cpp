#include <iostream>
#include <cmath>
using namespace std;
int main() {
    double x, b, z, y;
    for (x = 1; x <= 2; x += 0.2) //10. в коді використаний for цикл: зовнішній перебирає x від 1 до 2 з кроком 0,2, внутрішній для кожного x перебирає b = 2, 4, 6, 8
    {
        for (b = 2; b <= 8; b += 2)
        {
            if (4 * b + x * x >= 0)
            {
                z = sqrt(4 * b + x * x) / 2;
                y = exp(x / 2) * pow(b, x) * (cos(z) + sin(z));
                cout << "x = " << x << " b = " << b << " z = " << z << " y = " << y << endl;
            }
            else
            {
                cout << "Обчислити неможливо" << endl;
            }
        }
    }
    return 0;
}