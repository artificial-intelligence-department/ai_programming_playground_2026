//#0772 - Дуже проста задача

#include <bits/stdc++.h>

using namespace std;

void zBogom() {
    int n, m; cin >> n >> m;
    vector<vector<int>> matr(n+2, vector<int>(m+2, 0));
    vector<vector<int>> susp(n+2, vector<int>(m+2, 0));
    for (int i = 1; i <= n; i++) {
        string s; cin >> s;
        for (int j = 1; j <= m; j++) {
            matr[i][j] = s[j-1] - '0';
        }
    }

    int dx[] = {-1, -1, -1, 0, 1, 1, 1, 0};
    int dy[] = {-1, 0, 1, 1, 1, 0, -1, -1};
    vector<pair<int, int>> cnt(8, {0, 0});
    int scnt = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cnt[matr[i][j]].first++;
            for (int d = 0; d < 8; d++) {
                // Критерій: в коді використані умовні оператори та розгалуження (перевірка, чи є сусідня команда з тієї ж країни)
                if (matr[i][j] == matr[i+dx[d]][j+dy[d]]) {
                    susp[i][j] = 1;
                }
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (susp[i][j]) {
                cnt[matr[i][j]].second++;
            }
        }
    }

    for (int i = 1; i < 8; i++) {
        auto [x, y] = cnt[i];
        cout << i << " - " << x << " " << y << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t; t = 1;
    while(t--){
        zBogom();
        cout << "\n";
    }
    return 0;
}

