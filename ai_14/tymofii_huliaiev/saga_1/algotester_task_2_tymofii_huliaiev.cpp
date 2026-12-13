#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    // Вказівники: пачки зберігаються в динамічному масиві, доступ до них через адресу
    long long *packs = new long long[n];
    for (int i = 0; i < n; i++) {
        cin >> *(packs + i);
    }

    long long eaten = 0;
    int i = 0;
    // While цикл: проходимо пачки, поки не переглянемо всі
    while (i < n) {
        // Умовні оператори та розгалуження: з порожньої пачки взяти нічого не можна
        if (packs[i] > 0) {
            eaten += packs[i] - 1;
        }
        i++;
    }

    cout << eaten << endl;

    delete[] packs;
    return 0;
}