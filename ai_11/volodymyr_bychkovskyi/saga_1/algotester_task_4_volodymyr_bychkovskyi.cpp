/*
Назва: Завдання 8, Algotester 4 - Тренер слонів
Автор: Бичковський Володимир
Група: ШІ-11
*/

#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    long long minX, maxX;
    cin >> minX;
    maxX = minX;

    // Цикл for та умовні оператори для пошуку крайніх координат котів
    for (int i = 1; i < n; i++) {
        long long x;
        cin >> x;

        if (x < minX) {
            minX = x;
        }
        if (x > maxX) {
            maxX = x;
        }
    }

    // Математична операція віднімання для обчислення мінімального часу збору
    cout << maxX - minX << "\n";

    return 0;
}