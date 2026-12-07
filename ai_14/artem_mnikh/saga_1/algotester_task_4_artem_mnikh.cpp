#include <iostream>
#include <algorithm>

using namespace std;

int a[1000005];
int ans[500005];

int main() {

    int n, m;
    cin >> n >> m;

    int total = n * m;
    for (int i = 0; i < total; ++i) {
        cin >> a[i];
    }

    sort(a, a + total);

    int k = 0;
    for (int i = 0; i < total - 1; ++i) {
        if (a[i] == a[i + 1]) {
            ans[k] = a[i];
            k++;
        }
    }

    cout << k << "\n";
    for (int i = 0; i < k; ++i) {
        cout << ans[i] << " ";
    }

    return 0;
}
