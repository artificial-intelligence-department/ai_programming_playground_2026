/*
    Алготестер. "Сет"
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;

    long long cnt[81] = {0};

    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;

        int c1 = s[0] - '1';
        
        int c2 = 2;
        if (s[1] == 'R') c2 = 0;
        else if (s[1] == 'G') c2 = 1;

        int c3 = 2;
        if (s[2] == 'F') c3 = 0;
        else if (s[2] == 'P') c3 = 1;

        int c4 = 2;
        if (s[3] == 'D') c4 = 0;
        else if (s[3] == 'S') c4 = 1;

        int id = c1 * 27 + c2 * 9 + c3 * 3 + c4;
        cnt[id]++;
    }

    long long ans = 0;

    for (int i = 0; i < 81; ++i) {
        if (cnt[i] >= 3) {
            ans += cnt[i] * (cnt[i] - 1) * (cnt[i] - 2) / 6;
        }
    }

    for (int i = 0; i < 81; ++i) {
        if (cnt[i] == 0) {
            continue;
        }
        for (int j = i + 1; j < 81; ++j) {
            if (cnt[j] == 0) {
                continue;
            }

            int a1 = i / 27, a2 = (i / 9) % 3, a3 = (i / 3) % 3, a4 = i % 3;
            int b1 = j / 27, b2 = (j / 9) % 3, b3 = (j / 3) % 3, b4 = j % 3;

            int c1 = (6 - a1 - b1) % 3;
            int c2 = (6 - a2 - b2) % 3;
            int c3 = (6 - a3 - b3) % 3;
            int c4 = (6 - a4 - b4) % 3;

            int k = c1 * 27 + c2 * 9 + c3 * 3 + c4;

            if (k > j && cnt[k] > 0) {
                ans += cnt[i] * cnt[j] * cnt[k];
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
