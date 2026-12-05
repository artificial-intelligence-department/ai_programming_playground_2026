#include <iostream>
#include <cmath>
using namespace std;

int main() {
    //Критерій 2: в коді використана як мінімум одна дійсна змінна
    float a = 5;

    float b = 2;
    float hx = 0.1;
    float y;

    //Критерій 10: в коді використаний for цикл
    for (float x = 1; x <= 3.0001; x += hx) {
        //Критерій 5: в коді використані умовні оператори та розгалуження
        if (x < b) {
            y = sin(abs(a * x + pow(b, a)));
        } else {
            y = cos(abs(a * x - pow(b, a)));
        }
        cout << "x = " << x << "\ty = " << y << endl;
    }
    return 0;
}