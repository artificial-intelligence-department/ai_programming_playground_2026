// Algotester: Яблука 
#include <iostream>

using namespace std;

const int MAXN = 2005;
long long a[MAXN], c[MAXN], min_c[MAXN];

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    for (int i = 0; i < n; ++i) cin >> a[i];

    long long b;
    cin >> b;

    for (int i = 0; i < n; ++i) {
        cin >> c[i];
        min_c[i] = c[i];
    }

    long long ans = -1;

    for (int k = 0; k < n; ++k) {
        long long current_cost = k * b;
        for (int i = 0; i < n; ++i) {
            if (k > 0) {
                long long next_price = c[(i + k) % n];
                if (next_price < min_c[i]) {
                    min_c[i] = next_price;
                }
            }
            current_cost += a[i] * min_c[i];
        }
        if (ans == -1 || current_cost < ans) {
            ans = current_cost;
        }
    }

    cout << ans << "\n";
    return 0;
}