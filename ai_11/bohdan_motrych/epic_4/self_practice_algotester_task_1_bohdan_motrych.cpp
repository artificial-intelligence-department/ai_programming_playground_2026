#include <iostream>
using namespace std;

long long a[100000];
int n;
long long k;

bool check(long long x) {
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        long long val = a[i] - x * (i + 1);

        if (val > 0) {
            sum += val;
        }

        if (sum >= k) {
            return true;
        }
    }

    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    cin >> n >> k;

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    long long l = -k;
    long long r = 1000000000LL;

    // Бінарний пошук
    while (l < r) {
        long long mid = l + (r - l + 1) / 2;

        if (check(mid)) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }

    long long ans = 0;

    for (int i = 0; i < n; i++) {
        long long val = a[i] - l * (i + 1);

        if (val > 0) {
            ans += val;
        }
    }

    cout << l << " " << ans << endl;

    return 0;
}