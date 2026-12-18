#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    // Вихідні значення фіксовані у варіанті 7. double зберігає дробові
    // значення та проміжні результати з подвійною точністю.
    const float a = 16.5f; // 16,5 точно представиме у float.
    const double b = 3.4;
    const double x = 0.61;

    // Після множення рівняння на e^(ax) − 1 члени з c зводяться до c·e^(ax).
    const double c = b * x * x / exp(a * x);
    // tan і sqrt обчислюють тангенс у радіанах та квадратний корінь.
    const double sum = x + b;
    const double tangent = tan(sum * sum);
    const double result = c * (x * x * x * tangent * tangent + a) / sqrt(sum);

    // Виведення зберігає малі ненульові значення c і S.
    cout << fixed << setprecision(10);
    cout << "c = " << c << '\n';
    cout << "S = " << result << '\n';
}
