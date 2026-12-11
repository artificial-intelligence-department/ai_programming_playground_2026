#include <iostream>

using namespace std;

// Критерій: рекурсивна функція - НСД за алгоритмом Евкліда викликає сама себе, щоб скоротити дріб
long long gcd(long long x, long long y) {
    if (y == 0) return x;
    return gcd(y, x % y);
}

bool inRange(long long v, long long lo, long long hi) {
    return v >= lo && v <= hi;
}

long long countPairs(long long k, long long a, long long b, long long c, long long d) {
    long long count = 0;
    // Критерій: оператори break і continue - break зупиняє перебір після кореня з k, continue пропускає числа, що не є дільниками
    for (long long x = 1; ; x++) {
        if (x * x > k) break;
        if (k % x != 0) continue;
        long long y = k / x;
        if (inRange(x, a, b) && inRange(y, c, d)) count++;
        if (x != y && inRange(y, a, b) && inRange(x, c, d)) count++;
    }
    return count;
}

int main() {
    long long a, b, c, d;
    cin >> a >> b >> c >> d;
    int n;
    cin >> n;
    long long all = (b - a + 1) * (d - c + 1);
    for (int i = 0; i < n; i++) {
        long long k;
        cin >> k;
        long long p = countPairs(k, a, b, c, d);
        if (p == 0) {
            cout << "0/1\n";
        } else {
            long long g = gcd(p, all);
            cout << p / g << "/" << all / g << "\n";
        }
    }
    return 0;
}
