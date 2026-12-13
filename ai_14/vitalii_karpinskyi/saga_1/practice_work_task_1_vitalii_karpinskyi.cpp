#include <iostream>
#include <cmath>

using namespace std;

int main() {
    // 3. Використані дійсні змінні з подвійною точністю для збереження вхідних даних та точного обчислення дробових результатів
    double a = 1.1;
    double b = 0.004;
    double x = 0.2;

    // 14. Використано математичні операції та математичні функції для обчислення результату
    double y = pow(sin(a * a), 3) - cbrt(x / b);
    double z = ((x * x) / a) + pow(cos(pow(x + b, 3)), 2);

    cout << "y = " << y << endl;
    cout << "z = " << z << endl;
    
    return 0;
}