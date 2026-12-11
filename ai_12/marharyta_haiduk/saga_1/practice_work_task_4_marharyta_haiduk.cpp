#include <iostream>
using namespace std;
int main() {
    double x, y; // 3. в коді використана як мінімум одна дійсна з подвійною точністю змінна: для збереження аргументу x і значення функції y
    cout << "Таблиця значень функції 2x^2 - 5x - 8:" << endl;
    cout << "x\ty" << endl;
    for (x = -4; x <= 4; x+=0.5)
    {
        y = 2 * x * x - 5 * x - 8;
        cout << x << "\t" << y << endl;
    }
    return 0;
}