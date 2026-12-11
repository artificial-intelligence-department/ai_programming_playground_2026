
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    const double PI = 3.14159;
    // Вимога 2: дійсні змінні (float) для цін, бо ціна має лише 2 знаки після коми і точності float достатньо
    float notebookPrice, coverPrice;
    double radius;
    // Вимога 1: цілочисельна змінна (int), бо кількість комплектів може бути тільки цілою
    int sets;
    cout << fixed << setprecision(2);
    cout << "Обчислення вартості покупки." << endl;
    cout << "Введіть початкові дані:" << endl;
    // Вимога 15: оператори виведення (cout) та введення (cin), щоб користувач сам вводив дані
    cout << "Ціна зошита (грн.) > ";
    cin >> notebookPrice;
    cout << "Ціна обкладинок (грн.) > ";
    cin >> coverPrice;
    cout << "Кількість комплектів (грн.) > ";
    cin >> sets;
    if (cin.fail() || notebookPrice < 0 || coverPrice < 0 || sets < 0) {
        cout << "Помилка: потрібно ввести невід'ємні числа." << endl;
        return 1;
    }
    double cost = (notebookPrice + coverPrice) * sets;
    cout << "Вартість покупки: " << cost << " грн." << endl;
    cout << endl << "Обчислення об'єму і площі поверхні кулі." << endl;
    cout << "Введіть радіус кулі (см) > ";
    cin >> radius;
    if (cin.fail() || radius < 0) {
        cout << "Помилка: радіус має бути невід'ємним числом." << endl;
        return 1;
    }
    double V = 3.0 / 4.0 * PI * pow(radius, 3);
    double S = 4 * PI * pow(radius, 2);
    cout << "Об'єм кулі: " << V << " куб.см." << endl;
    cout << "Площа поверхні кулі: " << S << " кв.см." << endl;
    return 0;
}