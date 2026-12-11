#include <iostream>

using namespace std;

const int MAX_SIZE = 100000;

void sortCoins(int coins[], int buffer[], int left, int right);

int main() {
    // Критерій 1. У змінній int зберігаємо кількість монет.
    int n;
    cin >> n;

    int coins[MAX_SIZE];
    int buffer[MAX_SIZE];
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }

    sortCoins(coins, buffer, 0, n - 1);

    int count = n / 2;
    // Критерій 5. Для непарного n беремо ще одну монету.
    if (n % 2 != 0) {
        count++;
    }

    long long sum = 0;
    for (int i = n - count; i < n; i++) {
        sum += coins[i];
    }

    cout << sum << '\n';

    return 0;
}

void sortCoins(int coins[], int buffer[], int left, int right) {
    if (left >= right) {
        return;
    }

    int middle = (left + right) / 2;
    sortCoins(coins, buffer, left, middle);
    sortCoins(coins, buffer, middle + 1, right);

    int i = left;
    int j = middle + 1;
    for (int k = left; k <= right; k++) {
        if (j > right || (i <= middle && coins[i] <= coins[j])) {
            buffer[k] = coins[i];
            i++;
        }
        else {
            buffer[k] = coins[j];
            j++;
        }
    }

    for (int k = left; k <= right; k++) {
        coins[k] = buffer[k];
    }
}
