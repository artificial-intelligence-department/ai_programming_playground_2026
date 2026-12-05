#include <iostream>
using namespace std;

// Критерій 16: в коді використано свою структуру даних - зберігає вхідні дані задачі
struct parkan {
    long long n, b, y;
};

// Критерій 12: в коді використано рекурсивну функцію
// Критерій 13: в коді використано параметри та аргументи функції 
long long findnsd(long long a, long long b) {
    if (b == 0) return a;
    return findnsd(b, a % b);
}

int main() {
    parkan p;
    cin >> p.n >> p.b >> p.y;

    long long nsk = p.b / findnsd(p.b, p.y) * p.y;

    long long m = p.n - 1;

    long long result = m / p.b + m / p.y - m / nsk;

    cout << result << endl;

    return 0;
}