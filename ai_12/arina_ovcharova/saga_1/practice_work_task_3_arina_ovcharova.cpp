#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

const double PI = 3.14159265358979323846;
const double BOLT_CM3 = 2.0;
const double CM3_IN_M3 = 1000000.0;

// Критерій: своя структура даних - Triangle і Box групують вхідні дані кожної з двох задач
struct Triangle {
    double a;
    double b;
    double angle;
};

struct Box {
    double h;
    double w;
    double s;
};

// Критерій: параметри та аргументи функції - value передається за посиланням, щоб функція записала введене число
bool readPositive(double &value) {
    if (!(cin >> value) || value <= 0) {
        return false;
    }
    return true;
}

int main() {
    Triangle t;
    // Критерій: оператори введення та виведення даних - діалог з користувачем і вивід результатів обох обчислень
    cout << "Обчислення площі трикутника." << endl;
    cout << "Введіть (через пропуск) довжини двох сторін (см) трикутника > ";
    if (!readPositive(t.a) || !readPositive(t.b)) {
        cout << "Помилка: сторони мають бути додатними числами." << endl;
        return 1;
    }
    cout << "Введіть величину кута між сторонами трикутника > ";
    if (!(cin >> t.angle) || t.angle <= 0 || t.angle >= 180) {
        cout << "Помилка: кут має бути більшим за 0 і меншим за 180 градусів." << endl;
        return 1;
    }
    double area = t.a * t.b * sin(t.angle * PI / 180) / 2;
    cout << fixed << setprecision(2);
    cout << "Площа трикутника: " << area << " кв.см." << endl;

    cout << endl << "Визначення кількості болтів у ящику." << endl;
    cout << "Введіть розміри ящика H, B, S (м) через пропуск > ";
    Box box;
    if (!readPositive(box.h) || !readPositive(box.w) || !readPositive(box.s)) {
        cout << "Помилка: розміри ящика мають бути додатними числами." << endl;
        return 1;
    }
    double volumeCm3 = box.h * box.w * box.s * CM3_IN_M3;
    long long bolts = (long long)floor(volumeCm3 / BOLT_CM3);
    cout << "Об'єм ящика: " << box.h * box.w * box.s << " куб.м (" << setprecision(0) << volumeCm3 << " куб.см)" << endl;
    cout << "Кількість болтів: " << bolts << " шт." << endl;
    return 0;
}
