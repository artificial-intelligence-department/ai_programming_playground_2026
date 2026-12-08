#include <iostream>

using namespace std;

long long gcd(long long x, long long y) {
    // Критерій: цикл while - алгоритм Евкліда повторюється, поки остача не стане 0, кількість кроків наперед невідома
    while (y != 0) {
        long long r = x % y;
        x = y;
        y = r;
    }
    return x;
}

int main() {
    int n;
    cin >> n;
    // Критерій: вказівники - votes вказує на пам'ять, виділену через new під n чисел
    // Критерій: одновимірний масив - зберігає кількість голосів кожної партії
    long long *votes = new long long[n];
    for (int i = 0; i < n; i++) {
        cin >> votes[i];
    }

    long long g = votes[0];
    for (int i = 1; i < n; i++) {
        g = gcd(g, votes[i]);
    }

    long long seats = 0;
    for (int i = 0; i < n; i++) {
        seats += votes[i] / g;
    }
    cout << seats << endl;

    delete[] votes;
    return 0;
}
