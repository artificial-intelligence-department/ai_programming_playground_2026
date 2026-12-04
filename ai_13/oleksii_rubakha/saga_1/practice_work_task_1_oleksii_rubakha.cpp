#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    const int PRECISION = 2; // Критерій 4: цілочисельна константа - кількість знаків після коми у виводі
    const double PI = 3.14159265358979;

    double R = 5.0; // Критерій 3: змінні подвійної точності - радіуси нижньої та верхньої основ
    double r = 3.0;
    float h = 4.0f; // Критерій 2: дійсна змінна float - висота зрізаного конуса

    // Критерій 14: математичні операції та функції (sqrt, pow) - обчислення твірної, площі та об'єму
    double l = sqrt(pow(h, 2) + (R - r));
    double S = PI * (R + r) * l + PI * pow(R, 2) + PI * pow(r, 2);
    double V = PI / 3 * (pow(R, 2) + pow(r, 2) + R * r) * h;

    cout << fixed << setprecision(PRECISION);
    cout << "Твірна l = " << l << endl;
    cout << "Площа поверхні S = " << S << " кв.од." << endl;
    cout << "Об'єм V = " << V << " куб.од." << endl;

    return 0;
}