/*
    Розрахункова робота. Завдання 3. Варіант 6.
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
#include <cmath>
using namespace std;
// 16. в коді використано свою структуру даних - структура triangle для параметрів трикутника
struct triangle {
    double base;
    double height;
    double area;
};

int main() {
    triangle t;
    // 17. в коді використано вказівники - вказівник p на структуру triangle
    triangle *p = &t;

    // 15. в коді використано оператори виведення та введення даних - cout виводить запрошення, cin зчитує підставу і висоту
    cout << "=== Обчислення площі трикутника ===\nВведіть початкові дані:\nПідстава(см) > ";
    cin >> p->base;
    cout << "Висота(см) > ";
    cin >> p->height;

    p->area = (p->base*p->height)/2;
    cout << "Площа трикутника " << p->area << " кв.см.\n";

    return 0;
}