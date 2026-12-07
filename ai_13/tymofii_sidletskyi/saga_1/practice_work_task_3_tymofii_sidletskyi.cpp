#include <iostream>
#include <iomanip>
#include <cmath>
using namespace::std;

int main () {
    const double p = 3.14;
    double d,t,r,V,S;
    int t1, t2; // Критерій 1 цілочисельна змінна - для перетворення часу
    cout << "Введіть дистанцію (метрів): ";
    cin >> d;
    cout << "Введіть час (хвилин.секунд): ";
    cin >> t;
    cout << "Дистанція: " << d << " м" << endl;
    t1 = (int)(t * 100) % 100;
    t2 = (int)t * 60 + t1;
    cout << "Час: " << (int)t << " хв " << t1 << " сек = " << t2 << " сек" << endl;
    cout << fixed << setprecision(2) << "Швидкість бігу = " << d / 1000 / t2 * 3600 << " км/год" << endl;

    cout << "Задача 2 - обчислення об'єму і площі поверхні кулі" << endl;
    cout << "Введіть радіус кулі: ";
    cin >> r;
    V = 4.0/3.0 * p * pow(r,3);
    S = 4.0 * p * pow(r,2);
    cout << "Об'єм = " << V << " куб. од." << endl << "Площа = " << S << " кв. од." << endl;
}