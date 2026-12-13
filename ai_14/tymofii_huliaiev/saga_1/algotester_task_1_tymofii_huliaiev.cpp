#include <iostream>

using namespace std;

// Цілочисельна константа: кількість номіналів купюр, яка не змінюється під час роботи
const int NOMINALS_COUNT = 9;

// Одновимірний масив: номінали купюр від найбільшого до найменшого для жадібного вибору
const int NOMINALS[NOMINALS_COUNT] = {500, 200, 100, 50, 20, 10, 5, 2, 1};

// Рекурсивна функція: на кожному кроці бере найбільший номінал і передає залишок далі
int countBills(int rest, int index) {
    if (rest == 0 || index == NOMINALS_COUNT) {
        return 0;
    }
    // Математичні операції: ділення дає кількість купюр, остача - суму, що лишилась
    int bills = rest / NOMINALS[index];
    return bills + countBills(rest % NOMINALS[index], index + 1);
}

int main() {
    // Цілочисельна змінна: вартість подарунка в гривнях
    int n;
    // Оператори введення та виведення даних: читаємо вартість і друкуємо відповідь
    cin >> n;
    // Параметри та аргументи функції: передаємо суму і номер стартового номіналу
    cout << countBills(n, 0) << endl;
    return 0;
}