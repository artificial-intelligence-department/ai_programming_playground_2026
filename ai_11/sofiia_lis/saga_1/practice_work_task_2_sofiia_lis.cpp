// Sofiia Lis AI-11 Saga 1, task 2, variant 16
#include <iostream>
#include <cmath>

using namespace std;

// 2. Використала дійсні змінні
const float hx = 0.2;
const float x_start = 0.5;
const float x_end = 3.1;
const float ha = 0.3;
const float a_start = 0.1;

int main() {
    // 10. Використала for цикл
    for (int i = 0; x_start + hx * i < x_end + hx; i++) {
        float x = x_start + hx * i;
        float a = a_start + ha * i;
        // 5. Використала умовні оператори та розгалуження
        if(x <= 2) {
            cout << "tg|x - 2a| (при a = " << a << ", а x = " << x << ") = " << tan(fabs(x - 2*a)) << endl;
        }
        else {
            cout << "cos(ax + 2) (при a = " << a << ", а x = " << x << ") = " << cos(a*x + 2) << endl;
        }
    }
    return 0;
}