#include <iostream>
#include <string>
#include <algorithm>
using namespace std;
 
int lps[1001][1001];
 
int main() {
    // Критерій 15: оператори введення та виведення cin і cout (зі швидким режимом) обробляють до 100000 запитів
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
    string s;
    int n;
    cin >> s >> n;
    int len = s.size();
 
    // Критерій 7: двовимірний масив lps[i][j] зберігає довжину найдовшого паліндрома-підпослідовності підрядка s[i..j]
    for (int i = len - 1; i >= 0; i--) {
        lps[i][i] = 1;
        for (int j = i + 1; j < len; j++) {
            if (s[i] == s[j]) {
                lps[i][j] = lps[i + 1][j - 1] + 2;
            } else {
                lps[i][j] = max(lps[i + 1][j], lps[i][j - 1]);
            }
        }
    }
 
    for (int q = 0; q < n; q++) {
        int l, r;
        cin >> l >> r;
        cout << (r - l + 1) - lps[l - 1][r - 1] << " ";
    }
    cout << endl;
    return 0;
}