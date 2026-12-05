#include <iostream>
#include <iomanip>

using namespace std;

// Критерій 16: своя структура даних для зберігання розмірів паралелепіпеда
struct Parallelepiped {
    double length;
    double width;
    double height;
};

// Критерій 13: параметри та аргументи функції для передачі даних у функції обчислення об'єму та ваги
double calcVolume(Parallelepiped box) {
    return box.length * box.width * box.height;
}

double poundsToKg(double pounds) {
    return pounds * 405.9 / 1000.0;
}

int main() {
    Parallelepiped box;

    // Критерій 15: оператори виведення та введення для діалогу з користувачем
    cout << "Завдання 1: Обчислення об'єму паралелепіпеда." << endl;
    cout << "Введіть початкові дані:" << endl;
    cout << "Довжина (см) > ";
    cin >> box.length;
    cout << "Ширина (см) > ";
    cin >> box.width;
    cout << "Висота (см) > ";
    cin >> box.height;

    double volume = calcVolume(box);
    cout << fixed << setprecision(2);
    cout << "Об'єм: " << volume << " куб.см." << endl << endl;

    cout << "Завдання 2: Перерахунок ваги з фунтів у кілограми (1 фунт = 405.9 г)." << endl;
    double pounds;
    cout << "Введіть вагу у фунтах > ";
    cin >> pounds;

    double kg = poundsToKg(pounds);
    cout << defaultfloat << pounds << " фунтів = " << fixed << setprecision(4) << kg << " кг." << endl;

    return 0;
}