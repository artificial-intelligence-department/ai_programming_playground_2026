#include <iostream>
#include <cmath>

using namespace std;

int main() {
    // 2. Використав змінні типу float, щоб задати початкові значення x та y з умови
    float x = 1.25f;
    float y = 0.93f;

    // 4. Використав цілочисельну константу для третього степеня, щоб не писати трійку щоразу в формулі
    const int STEPIN = 3;

    // 3. Використав змінні double для проміжних дій і результату, щоб зберегти точність при діленні
    // 14. Використав математичні функції (pow, exp, cos, sin), щоб порахувати вираз по частинах
    double p1 = pow(x + y, 2) / pow(x + 4, STEPIN);
    double p2 = exp(-(x - 2)) + (pow(x, STEPIN) + 4);
    double a = (1 - y) * (p1 / p2);

    double p3 = 1 + cos(y - 2);
    double p4 = pow(x, 4.0 / 2.0) + pow(sin(y - 2), 2);
    double b = p3 / p4;

    double p = a / b;

    // 15. Використав оператор виведення cout, щоб показати фінальну відповідь на екрані
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;    
    cout << "p = " << p << endl;

    return 0; 
}