/*
Назва: Завдання 5, Algotester 1 - Непарний масив
Автор: Бичковський Володимир
Група: ШІ-11
*/

#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    // Вказівники та динамічні одновимірні масиви для роздільного зберігання парних і непарних чисел
    int* evens = new int[n];
    int* odds = new int[n];
    int evenCount = 0;
    int oddCount = 0;

    // Цикл for та розгалуження if-else для розподілу елементів за парністю
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;

        if (value % 2 == 0) {
            evens[evenCount++] = value;
        } else {
            odds[oddCount++] = value;
        }
    }

    // Умовні оператори для перевірки можливості чергування парності та виведення результату
    if (evenCount - oddCount > 1 || oddCount - evenCount > 1) {
        cout << -1 << "\n";
    } else if (oddCount > evenCount) {
        for (int i = 0; i < evenCount; i++) {
            cout << odds[i] << " " << evens[i] << " ";
        }
        cout << odds[oddCount - 1] << "\n";
    } else if (evenCount > oddCount) {
        for (int i = 0; i < oddCount; i++) {
            cout << evens[i] << " " << odds[i] << " ";
        }
        cout << evens[evenCount - 1] << "\n";
    } else {
        for (int i = 0; i < evenCount; i++) {
            cout << evens[i] << " " << odds[i] << (i + 1 < evenCount ? " " : "\n");
        }
    }

    // Звільнення динамічної пам'яті через вказівники після завершення обчислень
    delete[] evens;
    delete[] odds;

    return 0;
}