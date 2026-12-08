/*
Сет, Момоток Артем, ШІ-13
*/
#include <iostream>
using namespace std;

int code(char c) {
    if (c == '1' || c == 'R' || c == 'F' || c == 'D') return 0;
    if (c == '2' || c == 'G' || c == 'P' || c == 'S') return 1;
    return 2; // '3', 'B', 'E', 'O'
}

// третя карта, яка разом з типами a і b утворює сет
int third(int a, int b) {
    int r = 0;
    int p = 27;
    for (int k = 0; k < 4; k++) {
        int x = a / p % 3;
        int y = b / p % 3;
        int z;
        if (x == y) z = x;
        else z = 3 - x - y;
        r += z * p;
        p /= 3;
    }
    return r;
}

int main() {
    int n;
    cin >> n;

    long long cnt[81] = {0};
    for (int i = 0; i < n; i++) {
        char s[8];
        cin >> s;
        int t = code(s[0]) * 27 + code(s[1]) * 9 + code(s[2]) * 3 + code(s[3]);
        cnt[t]++;
    }

    long long ans = 0;

    // три карти одного типу: усі характеристики однакові
    for (int a = 0; a < 81; a++) {
        long long k = cnt[a];
        ans += k * (k - 1) * (k - 2) / 6;
    }

    // три різні типи; рахуємо кожну трійку один раз (c > b)
    for (int a = 0; a < 81; a++) {
        for (int b = a + 1; b < 81; b++) {
            int c = third(a, b);
            if (c > b) ans += cnt[a] * cnt[b] * cnt[c];
        }
    }

    cout << ans << '\n';
    return 0;
}