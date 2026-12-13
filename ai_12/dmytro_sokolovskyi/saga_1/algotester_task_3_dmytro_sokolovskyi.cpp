#include <iostream>
using namespace std;

int n, m, ans = 0;
int a[4][4]; 

void solve(int r, int c) {
    if (r == n) {
        for (int j = 0; j < m; j++) {
            int colSum = 0;
            for (int i = 0; i < n; i++) {
                colSum += a[i][j];
            }
            if (colSum % 2 != 0) {
                return;
            }
        }
        ans++;
        return;
    }
    int nextR, nextC;
    if (c + 1 == m) {
        nextR = r + 1;
        nextC = 0;
    } else {
        nextR = r;
        nextC = c + 1;
    }

    for (int val = 0; val <= 1; val++) {
        a[r][c] = val;
        if (c + 1 == m) {
            int rowSum = 0;
            for (int j = 0; j < m; j++) {
                rowSum += a[r][j];
            }
            if (rowSum % 2 != 0) {
                continue;
            }
        }

        solve(nextR, nextC);
    }
}
int main() {
    cin >> n >> m;
    solve(0, 0);
    cout << ans << "\n";
    return 0;
}