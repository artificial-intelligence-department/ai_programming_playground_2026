#include <iostream>

using namespace std;

const int MAX_SIZE = 100;

bool canSplit(int* numbers, int n, int total);

int main() {
    int n;
    cin >> n;

    // Критерій 6. У масиві numbers зберігаємо всі числа послідовності.
    int numbers[MAX_SIZE];
    int total = 0;

    for (int i = 0; i < n; i++) {
        cin >> numbers[i];
        total += numbers[i];
    }

    if (canSplit(numbers, n, total)) {
        cout << "TAK\n";
    }
    else {
        cout << "NI\n";
    }

    return 0;
}

// Критерій 17. Функція отримує вказівник на перший елемент масиву.
bool canSplit(int* numbers, int n, int total) {
    int leftSum = 0;

    for (int i = 0; i < n - 1; i++) {
        leftSum += numbers[i];
        int rightSum = total - leftSum;

        if (leftSum == rightSum) {
            return true;
        }
    }

    return false;
}
