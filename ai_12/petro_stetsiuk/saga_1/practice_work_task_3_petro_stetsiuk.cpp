/* 
Petro Stetsiuk 
AI-12 
Task 3
Variant 4
*/
#include <iostream>
#include <cmath>
using namespace std;
int main() {
    // вартість покупки
    float p1, p2;   // p1 - ціна зошита, p2 - ціна олівця
    int n1, n2;     // n1 - кількість зошитів, n2 - кількість олівців

    cout << "Обчислення вартості покупки." << endl;
    cout << "Введіть початкові дані:" << endl;
    cout << "Ціна зошита (грн.) > ";
    cin >> p1;
    cout << "Кількість зошитів > ";
    cin >> n1;
    cout << "Ціна олівця (грн.) > ";
    cin >> p2;
    cout << "Кількість олівців > ";
    cin >> n2;

    // введені мають бути числа, не менші за нуль
    if (!cin || p1 < 0 || n1 < 0 || p2 < 0 || n2 < 0) {
        cout << "Помилка введення" << endl;
        return 1;
    }

    float sum = p1 * n1 + p2 * n2;
    cout << "Вартість покупки: " << sum << " грн." << endl;

    // Частина 2: об'єм порожнистого циліндра r1 - радіус циліндра, r2 - радіус отвору, h - висота 
    const double PI = 3.14159265;
    double r1, r2, h;

    cout << "Введіть r1, r2, h: ";
    cin >> r1 >> r2 >> h;

    // отвір має бути меншим за сам циліндр
    if (!cin || r2 < 0 || r1 <= r2 || h <= 0) {
        cout << "Помилка введення" << endl;
        return 1;
    }

    double V = PI * h * (pow(r1, 2) - pow(r2, 2));
    cout << "Об'єм циліндра: V = " << V << endl;
}