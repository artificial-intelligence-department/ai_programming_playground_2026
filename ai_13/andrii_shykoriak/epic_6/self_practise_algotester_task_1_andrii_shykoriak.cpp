#include <iostream>
using namespace std;

const int MAXN = 100005;
long long bit[MAXN];
int n, m;

void add(int idx, long long val) {
    for (; idx <= n; idx += idx & -idx) {
        bit[idx] += val;
    }
}


long long query(int idx) {
    long long sum = 0;
    for (; idx > 0; idx -= idx & -idx) {
        sum += bit[idx];
    }
    return sum;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        long long val;
        cin >> val;
        add(i, val);
    }

    for (int q = 0; q < m; q++) {
        int var;
        cin >> var;

        if (var == 1) {
            long long x;
            cin >> x;

            int low = 0, high = n, ans = 0;
            while (low <= high) {
                int mid = low + (high - low) / 2;
                if (query(mid) <= x) {
                    ans = mid;
                    low = ++mid;
                } else {
                    high = --mid;
                }
            }
            cout << ans << "\n";
        } 
        else if (var == 2) {
            int idx;
            long long d;
            cin >> idx >> d;
            add(idx, d);
        }
    }

    return 0;
}
