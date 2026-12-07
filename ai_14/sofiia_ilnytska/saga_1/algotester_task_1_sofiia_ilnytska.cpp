#include <iostream>
using namespace std;

// Вимога 16: в коді використано свою структуру даних
struct Office { int length; int number; };

int main() {
    int n;
    cin >> n;
    Office* offices = new Office[n];
    for (int i = 0; i < n; i++) {
        cin >> offices[i].length;
        offices[i].number = i + 1;
    }

    // Вимога 6: в коді використаний одновимірний масив
    int count[10001] = {0};
    int i = 0;
    // Вимога 9: в коді використаний while цикл
    while (i < n) {
        count[offices[i].length]++;
        i++;
    }
    for (int i = 1; i <= 10000; i++) {
        count[i] += count[i - 1];
    }

    Office *sorted = new Office[n];
    for (int i = n - 1; i >= 0; i--) {
        int length = offices[i].length;
        int position = count[length] - 1;
        sorted[position] = offices[i];
        count[length]--;
    }

    for (int i = 0; i < n; i++) {
        cout << sorted[i].number << " ";
    }

    delete[] offices;
    delete[] sorted;
    return 0;
}