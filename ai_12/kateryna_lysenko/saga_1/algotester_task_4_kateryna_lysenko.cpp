#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

const int LIMIT = 100;

// 16. Власна структура даних зберігає чисельник і знаменник дробу
struct Fraction {
    long long num;
    long long den;
};

long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

void reduce(Fraction *f) {
    long long g = gcd(f->num, f->den);
    f->num /= g;
    f->den /= g;
}

int main() {
    int m, n;

    do {
        if (!(cin >> m >> n)) return 0;
    } while (n < 0 || n >= m);

    Fraction f = {(long long)m + 1, (long long)m - n + 1};
    reduce(&f);

    double answer = (double)f.num / f.den;

    cout << fixed << setprecision(10) << answer << endl;

    double term[LIMIT + 1];
    int part[LIMIT + 1][2];

    term[0] = 1;
    for (int k = 1; k <= LIMIT; k++) {
        if (k > n) break;

        part[k][0] = n - k + 1;
        part[k][1] = m - k + 1;
        term[k] = term[k - 1] * part[k][0] / part[k][1];
    }

    float sum = 0;
    int k = -1;

    while (k < n && k < LIMIT) {
        k++;
        if (term[k] < 1e-9) continue;
        sum += term[k];
    }

    if (n <= LIMIT) {
        cerr << "Difference: " << fabs(answer - sum) << endl;
    }

    return 0;
}