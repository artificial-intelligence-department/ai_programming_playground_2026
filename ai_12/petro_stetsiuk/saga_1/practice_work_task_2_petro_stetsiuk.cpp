/* 
Petro Stetsiuk 
AI-12 
Task 2 
Variant 25
*/
#include <iostream>
#include <cmath>
using namespace std;
int main() {
    const int N = 10;       // кількість доданків цілочисельна константа
    double x, y = 0;        // y накопичує суму

    cout << "Введіть x: ";
    // Перевірка введення: якщо введено не число, програма завершується
    if (!(cin >> x)) {
        cout << "Помилка: потрібно ввести число" << endl;
        return 1;
    }

    // Цикл for перебирає i від 1 до 10 та додає черговий доданок до суми 
    for (int i = 1; i <= N; i++) {
        y += pow(x, i) / i;
        cout << "i = " << i << ", y = " << y << endl;
    }

    cout << "Кінцевий результат: y = " << y << endl;   // сума всіх 10 доданків
}