#include <iostream>
#include <cmath>

using namespace std;

const int CM3_IN_M3 = 1000000;
const int BOLT_VOLUME = 2;

int main(){

    const double pi = 3.14159265358979;

    cout << "Обчислення площі трикутника." << endl;

    // Дійсні змінні (float) — довжини сторін (см), кут (градуси) та площа трикутника
    float sideA = 0, sideB = 0, angle = 0, area = 0;

    // Цикл do-while — запит виконується хоча б один раз і повторюється, поки дані некоректні
    do {
        cout << "Введіть (через пропуск) довжини двох сторін (см) трикутника > ";
        cin >> sideA >> sideB;
        cout << "Введіть величину кута між сторонами трикутника > ";
        cin >> angle;

        if (sideA <= 0 || sideB <= 0 || angle <= 0 || angle >= 180){
            cout << "Помилка: сторони мають бути додатними, а кут — від 0 до 180." << endl;
        }
    } while (sideA <= 0 || sideB <= 0 || angle <= 0 || angle >= 180);

    area = 0.5 * sideA * sideB * sin(angle * pi / 180);

    cout << "Площа трикутника: " << area << " кв.см." << endl << endl;

    cout << "Визначення числа болтів у ящику." << endl;

    double H = 0, B = 0, S = 0, volume = 0;

    do {
        cout << "Введіть розміри ящика H B S (м, через пропуск) > ";
        cin >> H >> B >> S;

        if (H <= 0 || B <= 0 || S <= 0){
            cout << "Помилка: усі розміри мають бути додатними." << endl;
        }
    } while (H <= 0 || B <= 0 || S <= 0);

    volume = H * B * S * CM3_IN_M3;

    long long bolts = volume / BOLT_VOLUME;

    cout << "Об'єм ящика: " << volume << " куб.см." << endl;
    cout << "У ящик поміститься болтів: " << bolts << endl;

    return 0;
}