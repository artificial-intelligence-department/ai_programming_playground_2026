#include <iostream>
using namespace std;

// Використовуємо рекурсію для обчислення суми перших n непарних чисел
// Передаємо введене число як аргумент у параметр n функції sumOdd.
long long sumOdd(int n) {
    if (n <= 0) {
        return 0;
    }

    return (2 * n - 1) + sumOdd(n - 1);
}

int main() {
    // Змінна n зберігає кількість членів ряду.
    int n;
    cout << "Введіть кількість членів ряду: ";
    cin >> n;

    cout << "Сума = " << sumOdd(n) << '\n';
    return 0;
}