#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <cmath>

using namespace std;

const double PI = 3.14159265358979;

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    // Дійсна змінна з подвійною точністю: радіуси, висота, твірна, площа й об'єм конуса
    double R, r, h;

    // Оператори введення та виведення даних: користувач сам задає розміри зрізаного конуса
    cout << "Обчислення площі поверхні та об'єму зрізаного конуса." << endl;
    cout << "Введіть радіус більшої основи R > ";
    cin >> R;
    cout << "Введіть радіус меншої основи r > ";
    cin >> r;
    cout << "Введіть висоту h > ";
    cin >> h;

    if (cin.fail() || R <= 0 || r <= 0 || h <= 0 || r >= R) {
        cout << "Помилка: R, r і h мають бути додатними числами, а r меншим за R." << endl;
        return 1;
    }

    // Математичні операції та функції: sqrt і pow для формул l, S та V з умови
    double l = sqrt(pow(h, 2) + (R - r));
    double S = PI * (R + r) * l + PI * pow(R, 2) + PI * pow(r, 2);
    double V = PI / 3 * (pow(R, 2) + pow(r, 2) + R * r) * h;

    cout << fixed << setprecision(2);
    cout << "Твірна l = " << l << endl;
    cout << "Площа поверхні S = " << S << endl;
    cout << "Об'єм V = " << V << endl;
    return 0;
}