// 0022 - Верховна Рада

#include <iostream>

using namespace std;

// Критерій 12: рекурсивна функція для знаходження НСД
long long nsd(long long a, long long b) {
    if (b == 0) {
        return a;
    }
    return nsd(b, a % b);
}

int main() {
    // Критерій 1: цілочисельна змінна int для збереження кількості партій
    int n;
    cin >> n;

    long long g = 0;
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        long long x;
        cin >> x;
        sum += x;
        g = nsd(g, x);
    }

    cout << sum / g << endl;

    return 0;
}