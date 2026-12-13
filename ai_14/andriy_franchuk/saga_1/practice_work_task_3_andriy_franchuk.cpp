#include <iostream>
#include <cmath>
#include <iomanip>

#define pi 3.14159

using namespace std;

// Критерій 13: в коді використано параметри та аргументи функції - функція отримує вхідні дані і змінну для результату

double Volume(double r1, double r2, double h) {
    return pi*h*(pow(r1, 2) - pow(r2, 2));
}

int main() {
    
    // Критерій 15: в коді використано оператори виведення та введення даних - виводить і зчитує значення
    cout << "Обчислення вартості покупки.\n";
    cout << "Введіть початкові дані:\n";
    double price_note = 0.0;
    cout << "Ціна зошита (грн.): ";
    cin >> price_note;

    // Критерій 1: в коді використана як мінімум одна цілочисельна змінна - число, кількість зошитів
    int N_note;
    cout << "Кількість зошитів: ";
    cin >> N_note;

    double price_pencil = 0.0;
    cout << "Ціна олівців (грн.): ";
    cin >> price_pencil;

    int N_pencil;
    cout << "Кількість олівців: ";
    cin >> N_pencil;

    cout << "Вартість покупки: " << N_note*price_note+N_pencil*price_pencil << " грн.\n";

    cout << "Обчислення об'єму порожнистого циліндра\n";
    double r1;
    double r2;
    double h;
    cout << "Введіть радіус 1: ";
    cin >> r1;
    cout << "Введіть радіус 2: ";
    cin >> r2;
    cout << "Введіть висоту: ";
    cin >> h;

    // Критерій 5: в коді використані умовні оператори та розгалуження - перевірка правильності вводу
    if (r1 > r2 && r2 > 0 && h > 0) {
        double volume = Volume(r1, r2, h);
        cout << fixed << setprecision(2);
        cout << "Об'єм: " << volume << " м3\n";
    } else {
        cout << "Неправильний ввід" << endl;
    }

    return 0;


}