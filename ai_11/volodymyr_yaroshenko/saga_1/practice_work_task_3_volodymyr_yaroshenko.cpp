#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

const double PI = 3.141592653589793;
// [Вимога 16] Власна структура даних: об'єднує радіус, об'єм і площу кулі
struct Sphere {
    double r;
    double volume;
    double area;
};
// [Вимога 17] Вказівник на структуру: функція змінює саму структуру, а не копію
void calcSphere(Sphere *s) {
    s->volume = (4.0 / 3.0) * PI * pow(s->r, 3);
    s->area = 4 * PI * pow(s->r, 2);
}

int main() {
    // [Вимога 4] Цілочисельна константа: кількість секунд у хвилині
const int SEC_IN_MIN = 60;
float dist = 0;
float timeInput = 0;
    // [Вимога 15] Введення і виведення даних
cout << "Введіть довжину дистанції (метрів): ";
cin >> dist;
cout << "Введіть час (хвилин.секунди): ";
cin >> timeInput;
int minutes = int(timeInput);
int seconds = int(round((timeInput - minutes) * 100));
int totalSec = minutes * SEC_IN_MIN + seconds;
cout << "Дистанція: " << dist << " м\n";
cout << "Час: " << minutes << " хв " << seconds << " с = " << totalSec << " с\n";
if (totalSec > 0) {
    float speed = dist / totalSec;
    cout << "Швидкість бігу = " << fixed << setprecision(2) << speed * 3.6 << " км/год\n";
    } else {
        cout << "Час має бути більшим за нуль.\n";
    }
// Обчислення об'єму та площі поверхні кулі
Sphere sp;
cout << "Введіть радіус кулі: ";
cin >> sp.r;
calcSphere(&sp);
cout << "Об'єм кулі: " << sp.volume << " куб.од\n";
cout << "Площа поверхні кулі: " << sp.area << " кв.од\n";
    return 0;
}