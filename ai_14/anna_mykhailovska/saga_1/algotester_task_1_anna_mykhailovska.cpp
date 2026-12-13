#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    //Критерій 6: одновимірний масив зберігає кількість кожної цифри
    int digits[10] = {0};

    //Критерій 8: цикл do while розбирає число на окремі цифри
    do {
        digits[n % 10]++;
        n /= 10;
    } while (n > 0);

    long long smallest = 0, largest = 0;

    for (int i = 9; i >= 0; i--) {
        for (int j = 0; j < digits[i]; j++) {
            largest = largest * 10 + i;
        }
    }

    for (int i = 1; i <= 9; i++) {
        if (digits[i] > 0) {
            smallest = i;
            digits[i]--;
            break;
        }
    }

    for (int i = 0; i <= 9; i++) {
        for (int j = 0; j < digits[i]; j++) {
            smallest = smallest * 10 + i;
        }
    }

    cout << smallest << " " << largest << endl;

    return 0;
}