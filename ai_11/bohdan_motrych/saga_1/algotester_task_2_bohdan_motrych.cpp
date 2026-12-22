#include <iostream>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long long n;
    cin >> n;

    long long ans = -1;
    long long p = 1;
    int d = 0;

    while (p <= n) { // Критерій 9: while цикл
        if ((n - p) % 7 == 0) {
            long long x = (n - p) / 7;
            long long cnt = d;

            long long t = x / p;
            cnt += t;
            x %= p;

            do { // Критерій 8: do while цикл
                cnt += x % 4;
                x /= 4;
            } while (x > 0);

            if (ans == -1 || cnt < ans) {
                ans = cnt;
            }
        }

        p *= 4;
        d++;
    }

    cout << ans;

    return 0;
}