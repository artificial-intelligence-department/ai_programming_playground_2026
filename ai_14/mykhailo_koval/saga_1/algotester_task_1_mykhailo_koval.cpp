#include <iostream>

using namespace std;

int main() {
    int n; // 1. в коді використана як мінімум одна цілочисельна змінна для введення розміру цілі
    cin >> n;

    char **target = new char*[n]; // 7. в коді використаний двовимірний масив та 17. в коді використано вказівники щоб виділити масив динамічно
    for (int i = 0; i < n; i++) {
        target[i] = new char[n];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> target[i][j];
        }
    }

    int score = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (target[i][j] == 'X') { //5. в коді використані умовні оператори та розгалуження щоб перевірити чи потрапив Ігор у клітинку
                int min = i;
                if (min > n - 1 - i) {
                    min = n - 1 - i;
                }
                if (min > j) {
                    min = j;
                }
                if (min > n - 1 - j) {
                    min = n - 1 - j;
                }
                score += (min + 1);
            }
        }
    }

    cout << score;

    for (int i = 0; i < n; i++) {
        delete[] target[i];
    }
    delete[] target;
    return 0;
}