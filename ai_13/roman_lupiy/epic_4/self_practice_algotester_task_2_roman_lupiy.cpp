/*
Задача:  Найдовший зростаючий підмасив (Self Practice Task 2)
Виконав: Лупій Роман
*/

#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    // Масив зберігати не потрібно: достатньо попереднього елемента
    // та довжини поточної зростаючої послідовності.
    long long previous;
    cin >> previous;

    int currentLength = 1;
    int bestLength = 1;

    for (int i = 1; i < n; i++) {
        long long value;
        cin >> value;

        if (value > previous) {
            currentLength++;           // послідовність продовжується
        }
        else {
            currentLength = 1;         // зростання перервалось — починаємо заново
        }

        if (currentLength > bestLength) {
            bestLength = currentLength;
        }

        previous = value;
    }

    cout << bestLength << endl;

    return 0;
}