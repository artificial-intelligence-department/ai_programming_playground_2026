#include <iostream>

using namespace std;

// Критерій 16. У структурі зберігаємо суму та кількість додатних чисел.
struct Statistics {
    double sum;
    int count;
};

int main() {
    Statistics stats = {0, 0};
    double number;

    cout << "Введіть додатні числа. Для завершення введіть 0." << endl;

    // Критерій 8. Цикл do while починає зі зчитування числа.
    do {
        // Критерій 11. break завершує введення, continue пропускає від'ємні числа.
        if (!(cin >> number) || number == 0) {
            break;
        }
        if (number < 0) {
            continue;
        }

        stats.sum += number;
        stats.count++;
    } while (true);

    cout << "Сума: " << stats.sum << endl;
    if (stats.count > 0) {
        double average = stats.sum / stats.count;
        cout << "Середнє арифметичне: " << average << endl;
    }
    else {
        cout << "Середнє арифметичне не визначено: немає додатних чисел." << endl;
    }

    return 0;
}
