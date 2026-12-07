#include <iostream>
#include <cmath>

using namespace std;

int main() {
    cout << "Перерахунок величини тимчасового інтервалу заданого у хвилинах у год і хв:\n";
    // 1. В коді використана цілочисельна змінна для зберігання часу у хвилинах
    int minutes;

    cout << "Введіть часовий інтервал у хв: ";
    cin >> minutes;
    if (cin.fail()) {
        cout << "Помилка вводу\n";
        return 0;
    }
    cin.ignore(10000, '\n');

    if (minutes < 0) {
        cout << "Помилка вводу, час не може бути від'ємним\n";
        return 0;
    }

    int totalH = minutes / 60;
    int totalM = minutes % 60;

    cout << minutes << " хвилин - це " << totalH << " год " << totalM << " хв\n";


    cout << "\n========Обчислення площі трикутника========\n";
    double x1, x2, y1, y2, x3, y3;
    // 15. В коді використано оператори виведення та введення для введення та зберігання даних користувача
    cout << "Введіть координати кутів трикутника (по парі через пробіл):\n";

    cout << "Кут 1: ";
    cin >> x1 >> y1;
    if (cin.fail()) {
        cout << "Помилка вводу\n";
        return 0; 
    }
    cout << "Кут 2: ";
    cin >> x2 >> y2;
    if (cin.fail()) {
        cout << "Помилка вводу\n";
        return 0; 
    }
    cout << "Кут 3: ";
    cin >> x3 >> y3;
    if (cin.fail()) {
        cout << "Помилка вводу\n";
        return 0; 
    }
    
    double a, b, c;
    a = sqrt(pow(x2 - x1, 2.0) + pow(y2 - y1, 2));
    b = sqrt(pow(x3 - x2, 2.0) + pow(y3 - y2, 2));
    c = sqrt(pow(x1 - x3, 2) + pow(y1 - y3, 2));

    if (a + b <= c || a + c <= b || b + c <= a) {
        cout << "Такого трикутника не існує\n";
        return 0;
    }

    double p = (a + b + c) / 2;
    double S = sqrt(p * (p - a) * (p - b) * (p - c));

    cout << "Площа такого трикутника: " << S << endl;

    return 0;
}