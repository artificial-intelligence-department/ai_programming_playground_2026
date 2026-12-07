#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int sumRecursive(const int* arr, int n) {
    if (n == 0) {
        return 0;
    }
    return arr[n - 1] + sumRecursive(arr, n - 1);
}

int main() {
    // 4. Цілочисельна константа задає кількість випадкових чисел і не змінюється в програмі
    const int N = 10;

    srand(static_cast<unsigned>(time(nullptr)));

    int answer;
    // 8. Цикл do while виконує генерацію принаймні один раз, а потім повторює її за бажанням користувача
    do {
        // 6. Одновимірний масив зберігає послідовність випадкових чисел
        int numbers[N];

        cout << "Випадкові числа: ";
        for (int i = 0; i < N; i++) {
            numbers[i] = rand() % 10 + 1;
            cout << numbers[i] << " ";
        }
        cout << endl;

        double average = static_cast<double>(sumRecursive(numbers, N)) / N;
        cout << "Середнє арифметичне: " << average << endl;

        cout << "Повторити? (1 - так, 0 - ні) > ";
        while (!(cin >> answer) || (answer != 0 && answer != 1)) {
            if (cin.eof()) {
                return 1;
            }
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Введіть 1 або 0 > ";
        }
    } while (answer == 1);

    return 0;
}