#include <iostream>

using namespace std;

// Цілочисельна константа — максимально допустиме значення n, за якого n! не переповнює 64-бітний цілий тип
const int MAX_N = 20;

// Рекурсивна функція — обчислює факторіал n! через базовий випадок та рекурсивний виклик
unsigned long long factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return (unsigned long long)n * factorial(n - 1);
}

int main() {
    int n = -1;
    cout << "Введіть ціле невід'ємне число n (0..20): ";
    cin >> n;

    // Цикл while — для повторного запиту числа n у разі некоректного введення або виходу за межі [0; 20]
    while (cin.fail() || n < 0 || n > MAX_N) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: введіть ціле число від 0 до " << MAX_N << ": ";
        cin >> n;
    }

    // Параметри та аргументи функції — передача аргументу n у функцію factorial(int n) для обчислення факторіала
    unsigned long long result = factorial(n);
    cout << n << "! = " << result << endl;

    return 0;
}
