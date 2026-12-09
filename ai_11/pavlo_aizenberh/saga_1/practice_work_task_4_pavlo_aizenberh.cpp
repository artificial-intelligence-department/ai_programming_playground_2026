#include <iostream>
using namespace std;

// Вимога 16: власна структура даних для збереження результатів
struct Statistics {
    double sum = 0;
    double min;
    double max;
    double average;
};

int main() {
    // Вимоги 1, 3: цілочисельна змінна та змінна подвійної точності
    int n;
    double x;

    Statistics result;

    // Вимога 8: цикл do while для перевірки кількості чисел
    do {
        // Вимога 15: введення та виведення даних
        cout << "Введіть кількість чисел: ";
        cin >> n;
    } while (n <= 0);

    // Вимога 10: цикл for для введення послідовності
    for (int i = 0; i < n; i++) {
        cout << "Введіть число: ";
        cin >> x;

        // Вимога 14: математична операція додавання
        result.sum += x;

        // Вимога 5: розгалуження для пошуку мінімуму та максимуму
        if (i == 0) {
            result.min = x;
            result.max = x;
        }
        else {
            if (x < result.min)
                result.min = x;

            if (x > result.max)
                result.max = x;
        }
    }

    // Вимога 14: обчислення середнього арифметичного
    result.average = result.sum / n;

    // Вимога 15: виведення результатів
    cout << "Середнє арифметичне: " << result.average << endl;
    cout << "Мінімальне число: " << result.min << endl;
    cout << "Максимальне число: " << result.max << endl;

    return 0;
}