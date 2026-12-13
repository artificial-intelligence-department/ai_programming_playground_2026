#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main() {
    // 3. В коді використана дійсна змінна з подвійною точністю (double) — для точного збереження вхідних параметрів x, y, z та результатів
    double x = 1.82;
    double y = 18.5;
    double z = -3.4;

    // 14. В коді використано математичні операції та математичні функції — для обчислення степеня (pow), кубічного кореня (cbrt) та модуля (fabs)
    double gamma = fabs(pow(x, y / x) - cbrt(y / x));
    double phi = (x - y) * ((y - z / (y - x)) / (1.0 + pow(y - x, 2)));

    // 15. В коді використано оператори виведення та введення даних (cout) — для виведення обчислених значень на екран
    cout << fixed << setprecision(6);
    cout << "gamma = " << gamma << endl;
    cout << "phi = " << phi << endl;

    return 0;
}