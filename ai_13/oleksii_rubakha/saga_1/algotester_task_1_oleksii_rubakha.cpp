#include <iostream>
#include <string>
#include <algorithm>

int main() {
    std::string s1, s2; std::cin >> s1 >> s2;

    int n = s1.size();
    int m = s2.size();

    static int nxt[100005][26]; // Критерій 7: двовимірний масив - nxt[i][c] це найближча позиція символу c у s1, починаючи з i

    for (int c = 0; c < 26; c++) {
        nxt[n][c] = n;
    }
    for (int i = n - 1; i >= 0; i--) {
        for (int c = 0; c < 26; c++) {
            nxt[i][c] = nxt[i + 1][c];
        }
        nxt[i][s1[i] - 'a'] = i;
    }

    int best = 0;
    int p = 0;
    for (int k = 0; k < m; k++) {
        best = std::max(best, k);
        int q = n;
        for (int c = 0; c < s2[k] - 'a'; c++) {
            q = std::min(q, nxt[p][c]);
        }
        if (q < n) {
            best = std::max(best, k + n - q);
        }
        int pos = nxt[p][s2[k] - 'a'];
        if (pos == n) break;
        p = pos + 1;
    }

    std::cout << n - best;

    return 0;
}