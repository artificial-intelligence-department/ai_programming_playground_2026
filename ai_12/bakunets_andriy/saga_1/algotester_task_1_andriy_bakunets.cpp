#include <iostream>

using namespace std;

long long cost(int n, long long a[], long long c[], long long b) {

    long long min[2000];

    for (int i = 0; i < n; i++) {
        min[i] = c[i];                   // Критерій 6 - одновимірний масив зберігає мінімальну ціну для кожної корзини
    }

    long long best = -1;

    for (long long s = 0; s < n; s++) {

        long long suma = s * b;

        for (int i = 0; i < n; i++) {
            long long cina = c[(i + s) % n];

            if (cina < min[i]) {
                min[i] = cina;
            }

            suma = suma + a[i] * min[i];
        }

        if (best == -1 || suma < best) {
            best = suma;
        }
    }

    return best;
}

int main() {

    int n = 0; // Критерій 1 - в коді використана як мінімум одна цілочисельна змінна

    cin >> n;

    long long a[2000];
    
    long long c[2000];

    long long b = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    cin >> b;

    for (int i = 0; i < n; i++) {
        cin >> c[i];
    }

    cout << cost(n, a, c, b) << endl;

    return 0;
}
