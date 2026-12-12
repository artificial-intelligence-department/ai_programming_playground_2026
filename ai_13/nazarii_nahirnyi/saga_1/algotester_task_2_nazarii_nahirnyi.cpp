#include <iostream>
using namespace std;

int a[1005];

int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    double lo = 0;
    double hi = 1000000000;
    for (int step = 0; step < 100; step++) {
        double mid = (lo + hi) / 2;
        long long count = 0;
        for (int i = 0; i < n; i++) {
            count += (long long)(a[i] / mid);
        }
        if (count >= m) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    cout.setf(ios::fixed);
    cout.precision(7);
    cout << lo << endl;
    return 0;
}
