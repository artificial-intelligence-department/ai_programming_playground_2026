#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    // Критерій 3: дійсна змінна з подвійною точністю (double) для точного збереження початкових значень і результатів
    double x = 1.82;
    double y = 18.5;
    double z = -3.4;

    // Критерій 14: математичні операції та функції pow, cbrt, fabs для обчислення значень гамма і фі за формулами
    double gamma = fabs(pow(x, y / x) - cbrt(y / x));
    double phi = (x - y) * (y - z / (y - x)) / (1.0 + pow(y - x, 2));

    cout << "x = " << x << ", y = " << y << ", z = " << z << endl;
    cout << fixed << setprecision(4);
    cout << "gamma = " << gamma << endl;
    cout << "phi = " << phi << endl;

    return 0;
}