//#2045 - Коні ходять по шахівниці

#include <bits/stdc++.h>

using namespace std;

void zBogom() {
    int n; cin >> n;
    vector<string> matr(8, string(8, '.'));
    int di[] = {-1, -2, -2, -1, 1, 2, 2, 1};
    int dj[] = {-2, -1, 1, 2, 2, 1, -1, -2};
    // Критерій: в коді використаний for цикл (перебір усіх n коней для позначення досяжних клітинок)
    for (int c = 0; c < n; c++) {
        string s; cin >> s;
        int i = s[0]-'a';
        int j = s[1]-'1';
        for (int d = 0; d < 8; d++) {
            int ni = i+di[d], nj = j+dj[d];
            if (0 <= ni && ni < 8 && 0 <= nj && nj < 8) {
                matr[ni][nj] = 'K';
            }
        }
    }

    for (int j = 8-1; j >= 0; j--) {
        for (int i = 0; i < 8; i++) {
            cout << matr[i][j];
        }
        cout << "\n";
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

