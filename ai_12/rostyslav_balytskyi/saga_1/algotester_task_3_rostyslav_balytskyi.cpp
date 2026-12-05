#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
 
static int nxt[100002][26];
 
int main() {
    string s1, s2;
    cin >> s1 >> s2;
    int n1 = s1.size(), n2 = s2.size();
 
    for (int c = 0; c < 26; c++) {
        nxt[n1][c] = n1;
    }
    for (int i = n1 - 1; i >= 0; i--) {
        for (int c = 0; c < 26; c++) {
            nxt[i][c] = nxt[i + 1][c];
        }
        nxt[i][s1[i] - 'a'] = i;
    }
 
    int best = 0;
    int pos = 0;
    for (int p = 0; p < n2; p++) {
        best = max(best, p);
        int limit = s2[p] - 'a';
        int j = n1;
        // Критерій 11: continue пропускає літери, яких немає в залишку рядка, а break зупиняє перебір на літері s2[p]
        for (int c = 0; c < 26; c++) {
            if (c >= limit) {
                break;
            }
            if (nxt[pos][c] == n1) {
                continue;
            }
            j = min(j, nxt[pos][c]);
        }
        if (j < n1) {
            best = max(best, p + n1 - j);
        }
        int m = nxt[pos][limit];
        if (m == n1) {
            break;
        }
        pos = m + 1;
    }
    cout << n1 - best << endl;
    return 0;
}