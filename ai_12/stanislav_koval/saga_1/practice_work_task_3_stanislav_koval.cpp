#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    double length, width, height;

    cout << "Обчислення площі поверхні паралелепіпеда.\n";
    cout << "Введіть початкові дані:\n";

    // Зчитуємо розміри паралелепіпеда. 
    cout << "Довжина (см) > ";
    cin >> length;
    if (length <= 0){
        cout << "Помилка: довжина повинна бути більше 0 см.\n";
        return 1;
    }

    cout << "Ширина (см) > ";
    cin >> width;
    if (width <= 0){
        cout << "Помилка: ширина повинна бути більше 0 см.\n";
        return 1;
    }

    cout << "Висота (см) > ";
    cin >> height;
    if (height <= 0){
        cout << "Помилка: висота повинна бути більше 0 см.\n";
        return 1;
    }

    double area = 2 * (length * width + length * height + width * height);

    // Виводимо обчислену площу поверхні.
    cout << fixed << setprecision(2);
    cout << "Площа поверхні: " << area << " кв.см.\n";

    cout << "Перерахуонк кілометрів у верстви:\n";
    
    // Задаємо дійсну змінну kilometers для зберігання введеної відстані в кілометрах.
    float kilometers;
    cout << "Введіть відстань (км) > ";
    cin >> kilometers;
    if (kilometers < 0){
        cout << "Помилка: відстань не може бути від'ємною.\n";
        return 1;
    }

    double versts = kilometers / 1.0668;
    cout << fixed << setprecision(4);
    cout << "Відстань у верстах: " << versts << '\n';

    return 0;
}