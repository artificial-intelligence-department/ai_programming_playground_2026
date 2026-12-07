#include <iostream>
using namespace std;

char s[1005];
int dp[1005][1005];

int main() {
    cin >> s;
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    for (int i = len; i >= 1; i--) {
        s[i] = s[i - 1];
    }
    for (int length = 1; length <= len; length++) {
        for (int i = 1; i + length - 1 <= len; i++) {
            int j = i + length - 1;
            if (i == j) {
                dp[i][j] = 1;
            } else if (s[i] == s[j]) {
                dp[i][j] = dp[i + 1][j - 1] + 2;
            } else if (dp[i + 1][j] > dp[i][j - 1]) {
                dp[i][j] = dp[i + 1][j];
            } else {
                dp[i][j] = dp[i][j - 1];
            }
        }
    }
    int n;
    cin >> n;
    for (int q = 0; q < n; q++) {
        int l, r;
        cin >> l >> r;
        cout << (r - l + 1) - dp[l][r];
        if (q < n - 1) {
            cout << " ";
        }
    }
    cout << endl;
    return 0;
}
