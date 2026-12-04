#include <iostream>
using namespace std;

// Критерій 16: власна структура даних - об'єднує три результати обчислення послідовності
struct Statistics {
    double average;
    double minimum;
    double maximum;
};

int main() {
    const int MAX_N = 100;
    double numbers[MAX_N]; // Критерій 6: одновимірний масив - зберігає введену послідовність чисел
    int n;

    // Критерій 8: цикл do while - повторює запит, доки кількість чисел не буде коректною
    do {
        cout << "Введіть кількість чисел (від 1 до " << MAX_N << "): ";
        if (!(cin >> n)) {
            cin.clear();
            cin.ignore(1000, '\n');
            n = 0;
        }
    } while (n < 1 || n > MAX_N);

    double sum = 0;
    for (int i = 0; i < n; i++) {
        cout << "Число " << i + 1 << ": ";
        cin >> numbers[i];
        sum += numbers[i];
    }

    double minValue = numbers[0];
    double maxValue = numbers[0];
    for (int i = 1; i < n; i++) {
        if (numbers[i] < minValue) {
            minValue = numbers[i];
        }
        if (numbers[i] > maxValue) {
            maxValue = numbers[i];
        }
    }

    Statistics result;
    result.average = sum / n;
    result.minimum = minValue;
    result.maximum = maxValue;

    cout << "Середнє арифметичне: " << result.average << endl;
    cout << "Мінімальне число: " << result.minimum << endl;
    cout << "Максимальне число: " << result.maximum << endl;

    return 0;
}