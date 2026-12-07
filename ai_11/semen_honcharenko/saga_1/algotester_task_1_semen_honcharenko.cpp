/*
    Розрахункова робота. Алготестер завдання 1. Депутатські краватки
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
using namespace std;

// 4. в коді використана як мінімум одна цілочисельна константа - MAX задає максимальну кількість краваток
const int MAX = 1000;

int main() {
    int n;
    int m;
    cin >> n >> m;

    // 6. в коді використаний одновимірний масив - arr зберігає довжини всіх зібраних краваток
    int arr[MAX];
    // 10. в коді використаний for цикл - кількість ітерацій відома заздалегідь (n)
    for (int i = 0; i < n; ++i) {
        cin >> arr[i];
    }

    double minLength = 0;
    double maxLength = 1e9;
    int step = 0;
    // 8. в коді використаний do while цикл - бінарний пошук виконується мінімум 1 раз
    do {
        double middleLength = (minLength + maxLength) / 2;
        long long piecesCount = 0;
        for (int i = 0; i < n; ++i) {
            piecesCount += (long long)(arr[i] / middleLength);
        }
        if (piecesCount >= m) {
            minLength = middleLength;
        }
        else {
            maxLength = middleLength;
        }
        ++step;
    } while (step < 100);

    cout << minLength << "\n";
    return 0;
}