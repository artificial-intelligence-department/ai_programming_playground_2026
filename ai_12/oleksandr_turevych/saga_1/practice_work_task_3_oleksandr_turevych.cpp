#include <iostream>
#include <cmath>
#include <iomanip>
#include <limits>

using namespace std;

int main() {
    cout << "Завдання 1: Обчислення швидкості бігу." << endl;

    double distance = 0.0;
    double timeInput = 0.0;

    // 15. Оператори виведення cout та введення cin даних використані для взаємодії з користувачем
    while (true) {
        cout << "Введіть довжину дистанції (метрів) > ";
        if (!(cin >> distance)) {
            if (cin.eof()) {
                return 0;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: введіть коректне число (використовуйте крапку для дробової частини)." << endl;
            continue;
        }
        int next = cin.peek();
        cin.ignore(10000, '\n');
        if (next != '\n' && next != ' ' && next != '\t' && next != '\r' && next != EOF) {
            cout << "Помилка: введіть коректне число без зайвих символів." << endl;
            continue;
        }
        if (distance <= 0) {
            cout << "Помилка: дистанція має бути більшою за 0." << endl;
            continue;
        }
        break;
    }

    // 1. Цілочисельна змінна int використана для зберігання цілої кількості хвилин та секунд
    int minutes = 0;
    int seconds = 0;
    int totalSeconds = 0;

    while (true) {
        cout << "Введіть час (хвилин.секунд) > ";
        if (!(cin >> timeInput)) {
            if (cin.eof()) {
                return 0;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: введіть коректне число у форматі хвилин.секунд (наприклад, 3.25)." << endl;
            continue;
        }
        int next = cin.peek();
        cin.ignore(10000, '\n');
        if (next != '\n' && next != ' ' && next != '\t' && next != '\r' && next != EOF) {
            cout << "Помилка: введіть коректне число без зайвих символів." << endl;
            continue;
        }
        if (timeInput <= 0) {
            cout << "Помилка: час має бути більшим за 0." << endl;
            continue;
        }
        minutes = (int)timeInput;
        seconds = (int)round((timeInput - minutes) * 100);
        if (seconds < 0 || seconds >= 60) {
            cout << "Помилка: кількість секунд має бути від 0 до 59." << endl;
            continue;
        }
        totalSeconds = minutes * 60 + seconds;
        if (totalSeconds <= 0) {
            cout << "Помилка: час має бути більшим за 0 секунд." << endl;
            continue;
        }
        break;
    }

    cout << "Дистанція: " << distance << " м" << endl;
    cout << "Час: " << minutes << " хв " << seconds << " с = " << totalSeconds << " с" << endl;

    double speed = (distance / totalSeconds) * 3.6;
    cout << fixed << setprecision(4);
    cout << "Швидкість бігу = " << speed << " км/год" << endl;

    cout << endl;
    cout << "Завдання 2: Обчислення об'єму та площі поверхні кулі." << endl;

    // 2. Дійсна змінна (float) використана для зберігання введеного радіуса кулі
    float r = 0.0f;
    while (true) {
        cout << "Введіть радіус кулі r > ";
        if (!(cin >> r)) {
            if (cin.eof()) {
                return 0;
            }
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: введіть коректне число." << endl;
            continue;
        }
        int next = cin.peek();
        cin.ignore(10000, '\n');
        if (next != '\n' && next != ' ' && next != '\t' && next != '\r' && next != EOF) {
            cout << "Помилка: введіть коректне число без зайвих символів." << endl;
            continue;
        }
        if (r <= 0) {
            cout << "Помилка: радіус має бути більшим за 0." << endl;
            continue;
        }
        break;
    }

    const double PI = 3.14159265358979323846;
    double surfaceArea = 4.0 * PI * r * r;
    double volumeCorrect = (4.0 / 3.0) * PI * r * r * r;
    double volumeBook = (3.0 / 4.0) * PI * r * r * r;

    cout << fixed << setprecision(2);
    cout << "Площа поверхні кулі (S = 4*pi*r^2) = " << surfaceArea << endl;
    cout << "Об'єм кулі (формула V = 4/3*pi*r^3) = " << volumeCorrect << endl;
    cout << "Об'єм якогось тіла (формула з методички V = 3/4*pi*r^3) = " << volumeBook << endl;

    return 0;
}
