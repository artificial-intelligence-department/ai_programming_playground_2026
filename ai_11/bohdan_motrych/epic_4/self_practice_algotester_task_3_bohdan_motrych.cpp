
#include <iostream>
using namespace std;

long long a[100000];

int n, k;

bool check(long long s) {
    int pos = 0;

    for (int i = 0; i < k; i++) {
        long long time = 0;

        while (pos < n && time < s) {
            time += a[pos];
            pos++;
        }

        if (pos == n)
            return true;
    }

    return pos == n;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> k;

    long long sum = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }

    long long l = 1;
    long long r = sum;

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