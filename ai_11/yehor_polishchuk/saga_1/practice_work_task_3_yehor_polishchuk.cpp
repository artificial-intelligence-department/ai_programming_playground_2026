#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    const double PI = 3.14159265358979;

    double a, b;
    int d;
    cout << "Обчислення вартості покупки."  << endl << "Введіть початкові дані:" << endl << "Ціна зошита (грн.) > ";
    cin >> a;
    cout << "Ціна обкладинок (грн.) > ";
    cin >> b;
    cout << "Кількість комплектів (грн.) > ";
    cin >> d;
    cout << "Вартість покупки: " << fixed << setprecision(2) << (a + b) * d << " грн." << endl;

    cout << endl;
    cout << "=== Обчислення 2: об'єм і площа поверхні кулі ===" << endl;

    double r;
    cout << "Введіть радіус кулі r > ";
    cin >> r;

    double V = 3.0 / 4.0 * PI * pow(r, 3);
    double S = 4.0 * PI * pow(r, 2);

    cout << "Об'єм кулі V = " << V << endl;
    cout << "Площа поверхні кулі S = " << S << endl;
    return 0;
}