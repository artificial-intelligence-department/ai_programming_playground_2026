#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
using namespace std;

const double PI = 3.14159265358979323846;

struct Purchase {
    float notebookPrice;
    float coverPrice;
    int sets;
};

// 17. Вказівник на структуру дозволяє передати покупку у функцію без копіювання
double purchaseCost(const Purchase* p) {
    return (p->notebookPrice + p->coverPrice) * p->sets;
}

double sphereVolume(double r) {
    return 4.0 / 3.0 * PI * pow(r, 3);
}

double sphereArea(double r) {
    return 4.0 * PI * r * r;
}

double readPositive(const char* prompt) {
    double value;
    // 15. Оператори виведення cout та введення cin спілкуються з користувачем
    cout << prompt;
    while (true) {
        if (cin >> value && value > 0) {
            cin.ignore(1000, '\n');
            return value;
        }
        if (cin.eof()) {
            exit(1);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Значення має бути додатним числом, повторіть > ";
    }
}

int main() {
    cout << fixed << setprecision(2);

    cout << "Зараз буде виконано: обчислення вартості покупки" << endl;

    // 1. Цілочисельна змінна зберігає кількість комплектів
    int sets;
    // 2. Дійсні змінні зберігають ціни, які можуть мати копійки
    float notebookPrice, coverPrice;

    notebookPrice = readPositive("Ціна зошита (грн.) > ");
    coverPrice = readPositive("Ціна обкладинки (грн.) > ");
    cout << "Кількість комплектів > ";

    // 9. Цикл while повторює введення, доки користувач не введе коректне значення
    while (true) {
        cin >> sets;
        if (cin.fail()) {
            if (cin.eof()) {
                return 1;
            }
            cin.clear();
            sets = 0;
        }
        cin.ignore(1000, '\n');
        if (sets <= 0) {
            cout << "Кількість має бути додатним цілим числом, повторіть > ";
            continue;
        }
        break;
    }

    Purchase purchase = {notebookPrice, coverPrice, sets};
    cout << "Вартість покупки: " << purchaseCost(&purchase) << " грн." << endl << endl;

    cout << "Зараз буде виконано: обчислення об'єму і площі поверхні кулі" << endl;
    double r = readPositive("Радіус кулі (см) > ");
    cout << "Об'єм кулі: " << sphereVolume(r) << " куб.см." << endl;
    cout << "Площа поверхні кулі: " << sphereArea(r) << " кв.см." << endl;

    return 0;
}