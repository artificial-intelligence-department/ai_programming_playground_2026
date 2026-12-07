// Sofiia Lis AI-11 Saga 1, task 3, variant 2
#include <iostream>
#include <iomanip>
using namespace std;

const double mInVerst = 1066.8;

// 13. Використала параметри і аргументи функції
double fromKmtoVerst(double km) {
    double verst = km * 1000 / mInVerst;
    return verst;
}

int main() {
    cout << "---Обрахунок площі поверхні паралелепіпеда---" << endl;
    // 15. Використала оператори вводу та виводу
    float l, w, h, S;
    cout << "Введіть початкові дані: " << endl << "Довжина (см) > ";
    cin >> l;
    cout << "Ширина (см) > ";
    cin >> w;
    cout << "Висота (см) > ";
    cin >> h;
    S = h*w*2 + l*w*2 + l*h*2;
    cout << fixed << setprecision(2) << "Площа поверхні: " << S << " кв.см." << endl;
    
    cout << "---Переведення з кілометрів у верстви---" << endl;

    double km;
    cout << "Введіть значення км: ";
    cin >> km;
    cout << "Значення у верствах: " << fromKmtoVerst(km) << endl;
    return 0;
}