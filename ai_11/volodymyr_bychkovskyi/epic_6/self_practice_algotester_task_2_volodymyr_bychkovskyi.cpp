/*
Назва: Примітивна довга арифметика
Автор: Бичковський Володимир
Група: ШІ-11
*/
#include <iostream>

using namespace std;

const int MAXN = 1000005;

struct Calculator {
    long long x;
    long long n;
    long long k;
    char digits[MAXN];
    int len;

    void read() {
        cin >> x >> n >> k;
    }

    void solve() {
        long long a = n;
        long long b = k;
        if (a > b) {
            long long temp = a;
            a = b;
            b = temp;
        }

        len = 0;
        long long carry = 0;
        long long limit = a + b - 2;

        for (long long i = 0; i <= limit; ++i) {
            long long c = 0;
            if (i < a) {
                c = i + 1;
            } else if (i < b) {
                c = a;
            } else {
                c = a + b - 1 - i;
            }

            long long val = c * x + carry;
            digits[len] = val % 10;
            len++;
            carry = val / 10;
        }

        while (carry > 0) {
            digits[len] = carry % 10;
            len++;
            carry /= 10;
        }

        for (int i = len - 1; i >= 0; --i) {
            cout << (int)digits[i];
        }
        cout << "\n";
    }
};

int main() {
    Calculator calc;
    calc.read();
    calc.solve();

    return 0;
}