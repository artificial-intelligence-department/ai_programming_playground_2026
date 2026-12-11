#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

const double PI = 3.14;

int main() {
    double r1;
    double r2;
    double res_r;
    double radius;
    double h;
    double s;

    cout << "Обчислення опору електричного ланцюга при паралельному з'єднанні елементів" << '\n';
    cout << "Введіть початкові дані: \n";
    
    do { //8.в коді використаний do while цикл для повторного вводу значень
        cout << "Величина першого опору(Ом): ";
        cin >> r1;
        if (r1 <= 0) {
            cout << "Опір має бути більший за 0. Введіть ще раз.\n";
        }
    } while (r1 <= 0);

    do {
        cout << "Величина другого опору(Ом): ";
        cin >> r2;
        if (r2 <= 0) {
            cout << "Опір має бути більший за 0. Введіть ще раз.\n";
        }
    } while (r2 <= 0);

    res_r = (r1 * r2) / (r1 + r2);
    cout << "Опір ланцюга: " << fixed << setprecision(2) << res_r << " Ом\n\n";

    cout << "Обчислення об'єму конуса" << '\n';
    cout << "Введіть початкові дані: \n";
    
    do {
        cout << "Радіус: ";
        cin >> radius;
        if (radius < 0) {
            cout << "Радіус не може бути від'ємним. Введіть ще раз.\n";
        }
    } while (radius < 0);

    do {
        cout << "Висота: ";
        cin >> h;
        if (h < 0) {
            cout << "Висота не може бути від'ємною. Введіть ще раз.\n";
        }
    } while (h < 0);
    
    s = (1.0 / 3.0) * PI * pow(radius, 2) * h;
    cout << "Об'єм конуса: " << fixed << setprecision(2) << s; 

    return 0;
}