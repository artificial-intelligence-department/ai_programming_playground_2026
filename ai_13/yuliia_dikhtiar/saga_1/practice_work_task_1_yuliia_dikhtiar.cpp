#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
    // Дійсна змінна з подвійною точністю (double) — для точного зберігання заданих параметрів a, b, x і результатів обчислень
    double a = 0.7;
    double b = 0.05;
    double x = 0.5;

    // Математичні операції та математичні функції (pow, sin, cos, sqrt) — для обчислення виразів R та S за формулами
    double sinVal = sin(x * (x + a));
    double R = (pow(x, 3) * (x + 1)) / pow(b, 2) - pow(sinVal, 2);

    double cosVal = cos(pow(x + b, 3));
    double S = sqrt((x * b) / a) + pow(cosVal, 2);

    cout << fixed << setprecision(6);
    cout << "R = " << R << endl;
    cout << "S = " << S << endl;

    return 0;
}
