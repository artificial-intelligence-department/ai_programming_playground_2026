#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MOD = 1000000007;

int main() {
    int n, m; cin >> n >> m;

    vector<string> g(n + 1);
    for (int i = 1; i <= n; i++) {
        string row;
        cin >> row;
        g[i] = " " + row;
    }

    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    dp[1][1] = 1;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (i == 1 && j == 1) continue;
            if (g[i][j] == '#') {
                dp[i][j] = 0;
                continue;
            }
            long long s = 0;
            if (i >= 2 && j >= 3) s += dp[i - 1][j - 2];
            if (i >= 3 && j >= 2) s += dp[i - 2][j - 1];
            dp[i][j] = s % MOD;
        }
    }

    cout << dp[n][m] << "\n";
    return 0;
}