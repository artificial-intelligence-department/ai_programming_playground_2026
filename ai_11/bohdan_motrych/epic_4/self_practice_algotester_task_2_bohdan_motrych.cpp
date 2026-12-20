#include <iostream>
using namespace std;

long long t[2005], z[2005], y[2005];

long long m, n;

bool check(long long T) {
    long long total = 0;

    for (int i = 0; i < n; i++) {
        long long cycle = z[i] * t[i] + y[i];

        long long q = T / cycle;
        long long r = T % cycle;

        long long cnt = q * z[i] + r / t[i];

        if (cnt > q * z[i] + z[i])
            cnt = q * z[i] + z[i];

        total += cnt;

        if (total >= m)
            return true;
    }

    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> m >> n;

    for (int i = 0; i < n; i++) {
        cin >> t[i] >> z[i] >> y[i];
    }

    long long l = 0;
    long long r = m * t[0] + ((m - 1) / z[0]) * y[0];

    // Бінарний пошук
    while (l < r) {
        long long mid = l + (r - l) / 2;

        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }

    cout << l << '\n';

    return 0;
}
