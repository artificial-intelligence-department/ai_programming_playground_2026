#include <iostream>
using namespace std;

int main() {
    //Критерій 2: змінні float зберігають розміри та площу з дробовими значеннями
    float a, b, h, s;

    cout << "Обчислення площі поверхні паралелепіпеда" << endl;

    cout << "Введіть довжину (см): ";
    cin >> a;

    cout << "Введіть ширину (см): ";
    cin >> b;

    cout << "Введіть висоту (см): ";
    cin >> h;

    s = 2 * (a * b + a * h + b * h);

    cout << "Площа поверхні: " << s << " кв. см" << endl;

    cout << "\nПереведення кілометрів у версти" << endl;

    //Критерій 4: цілочисельна константа задає кількість метрів в одному кілометрі
    const int metersInKm = 1000;
    const float metersInVerst = 1066.8f;
    float km, versts;

    cout << "Введіть відстань у кілометрах: ";
    cin >> km;

    versts = km * metersInKm / metersInVerst;

    cout << "Відстань у верстах: " << versts << endl;

    return 0;
}