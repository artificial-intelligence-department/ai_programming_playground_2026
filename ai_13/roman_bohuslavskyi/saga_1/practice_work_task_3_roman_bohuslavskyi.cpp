#include <iostream>
#include <iomanip>

using namespace std;

double findVolume(double length, double width, double height);

int main() {
    double length, width, height;

    cout << "Обчислення об'єму паралелепіпеда." << endl;
    cout << "Введіть початкові дані:" << endl;

    // Критерій 15. Через cout показуємо запити, через cin зчитуємо розміри.
    cout << "Довжина (см) > ";
    if (!(cin >> length)) {
        return 0;
    }

    cout << "Ширина (см) > ";
    if (!(cin >> width)) {
        return 0;
    }

    cout << "Висота (см) > ";
    if (!(cin >> height)) {
        return 0;
    }

    // Критерій 13. Передаємо три розміри як аргументи функції findVolume.
    double volume = findVolume(length, width, height);
    cout << fixed << setprecision(2) << "Об'єм: " << volume << " куб.см." << endl;

    // Критерій 2. Змінна float дає змогу ввести дробову вагу у фунтах.
    float pounds;

    cout << endl << "Перерахунок ваги з фунтів у кілограми." << endl;
    cout << "Вага (фунти) > ";
    if (!(cin >> pounds)) {
        return 0;
    }

    double kilograms = pounds * 0.4059;
    cout << setprecision(4) << "Вага: " << kilograms << " кг" << endl;

    return 0;
}

double findVolume(double length, double width, double height) {
    return length * width * height;
}
