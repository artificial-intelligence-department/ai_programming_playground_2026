#include <iostream>
#include <algorithm>

using namespace std;

long long minDistrust(int *want, int n) {
    sort(want, want + n);
    int median = want[n / 2];
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (want[i] > median) ? want[i] - median : median - want[i];
    }
    return sum;
}

int main() {
    // Критерій: цілочисельна змінна - n зберігає кількість друзів, яка завжди ціла
    int n;
    cin >> n;
    int *borsch = new int[n];
    int *potato = new int[n];
    int *salad = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> borsch[i] >> potato[i] >> salad[i];
    }

    long long answer = minDistrust(borsch, n) + minDistrust(potato, n) + minDistrust(salad, n);
    cout << answer << endl;

    delete[] borsch;
    delete[] potato;
    delete[] salad;
    return 0;
}
