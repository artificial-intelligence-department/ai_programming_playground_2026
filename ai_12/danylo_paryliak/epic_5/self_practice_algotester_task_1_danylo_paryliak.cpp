#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int k;
    if (!(cin >> k)) return 0;

    int a[100];
    int n = 0;
    int count = 1;

    while (count < k) {
        int x = min(count, k - count);
        a[n++] = x;
        count += x;
    }

    cout << n << "\n";
    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i + 1 == n ? "" : " ");
    }
    cout << "\n";

    return 0;
}
