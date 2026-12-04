/*
    Сет, Нагірний Назарій, ШІ-13
*/
#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    cin >> n;

    long long cnt[81] = {0};

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;

        int a = s[0] - '1';

        int b;
        if (s[1] == 'R') {
            b = 0;
        } else if (s[1] == 'G') {
            b = 1;
        } else {
            b = 2;
        }

        int c;
        if (s[2] == 'F') {
            c = 0;
        } else if (s[2] == 'P') {
            c = 1;
        } else {
            c = 2;
        }

        int d;
        if (s[3] == 'D') {
            d = 0;
        } else if (s[3] == 'S') {
            d = 1;
        } else {
            d = 2;
        }

        int id = a * 27 + b * 9 + c * 3 + d;
        cnt[id]++;
    }

    long long ans = 0;

    for (int i = 0; i < 81; i++) {
        ans += cnt[i] * (cnt[i] - 1) * (cnt[i] - 2) / 6;
    }

    for (int i = 0; i < 81; i++) {
        for (int j = i + 1; j < 81; j++) {
            int k = 0;
            int p = 1;
            int x = i;
            int y = j;

            for (int t = 0; t < 4; t++) {
                int d1 = x % 3;
                int d2 = y % 3;
                int d3 = (6 - d1 - d2) % 3;
                k += d3 * p;
                p *= 3;
                x /= 3;
                y /= 3;
            }

            if (j < k) {
                ans += cnt[i] * cnt[j] * cnt[k];
            }
        }
    }

    cout << ans << "\n";
}