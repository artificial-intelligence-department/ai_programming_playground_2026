#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

void printArray(const int* values, int size) {
    if (size == 0) {
        cout << "(порожній масив)";
    }
    for (int i = 0; i < size; ++i) {
        if (i > 0) cout << ' ';
        cout << *(values + i);
    }
    cout << '\n';
}

int main() {
    const int maxSize = 100;
    int values[2 * maxSize];
    int size, position;
    cout << "Введіть кількість елементів N і номер K для видалення: ";
    if (!(cin >> size >> position) ||
        size < 1 || size > maxSize || position < 1 || position > size) {
        cout << "Помилка: потрібно 1 <= K <= N <= 100.\n";
        return 1;
    }

    srand(static_cast<unsigned>(time(nullptr)));
    for (int i = 0; i < size; ++i) {
        *(values + i) = rand() % 41 - 20;
    }
    cout << "Початковий масив: ";
    printArray(values, size);

    for (int i = position; i < size; ++i) {
        *(values + i - 1) = *(values + i);
    }
    --size;

    int resultSize = size;
    for (int i = 0; i < size; ++i) {
        if (*(values + i) % 2 == 0) ++resultSize;
    }

    // Заповнюємо справа наліво, щоб зберегти ще не прочитані елементи.
    int write = resultSize;
    for (int read = size; read > 0; --read) {
        const int value = *(values + read - 1);
        if (value % 2 == 0) *(values + --write) = 0;
        *(values + --write) = value;
    }

    cout << "Результат: ";
    printArray(values, resultSize);
}
