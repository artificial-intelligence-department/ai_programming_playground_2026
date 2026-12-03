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
int minutes = 0;
int seconds = 0;
    // [Вимога 15] Введення і виведення даних
    do {
        cout << "Введіть довжину дистанції (метрів): ";
        cin >> dist;
        if (cin.fail() || dist <= 0) {
            cout << "Помилка: введіть додатне число.\n";
            cin.clear();                                         
            cin.ignore(10000, '\n'); 
            dist = 0;
        }
    } while (dist <= 0);
    do {
        cout << "Введіть час (хвилин.секунди): ";
        cin >> timeInput;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            timeInput = 0;
        }
        minutes = int(timeInput);
        seconds = int(round((timeInput - minutes) * 100));
        if (timeInput <= 0 || seconds >= SEC_IN_MIN) {
            cout << "Помилка: час має бути додатним, секунд має бути менше 60 (наприклад, 12.30).\n";
            timeInput = 0;
        }
    } while (timeInput <= 0);

int totalSec = minutes * SEC_IN_MIN + seconds;
cout << "Дистанція: " << dist << " м\n";
cout << "Час: " << minutes << " хв " << seconds << " с = " << totalSec << " с\n";
float speed = dist / totalSec;
cout << "Швидкість бігу = " << fixed << setprecision(2) << speed * 3.6 << " км/год\n";
    // Обчислення об'єму та площі поверхні кулі
Sphere sp;
sp.r = 0;
    do {
        cout << "Введіть радіус кулі: ";
        cin >> sp.r;
        if (cin.fail() || sp.r <= 0) {
            cout << "Помилка: радіус має бути додатним числом.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            sp.r = 0;
        }
    } while (sp.r <= 0);
calcSphere(&sp);
cout << "Об'єм кулі: " << sp.volume << " куб.од\n";
cout << "Площа поверхні кулі: " << sp.area << " кв.од\n";
    return 0;
}