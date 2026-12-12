#include <iostream>
#include <string>
using namespace std;

const int MAX_LEN = 100;
const long long CAP = 2000000000LL;

// Критерій 7: двовимірний масив, трикутник Паскаля: C[i][j] - скільки способів вибрати j змін серед i цифр
long long C[MAX_LEN + 1][MAX_LEN + 1];

bool isLucky(int x) {
    if (x <= 0) return false;
    while (x > 0) {
        int d = x % 10;
        if (d != 4 && d != 7) return false;
        x /= 10;
    }
    return true;
}

long long ways(int rem, int changes) {
    long long total = 0;
    for (int add = 0; add <= rem; add++) {
        if (isLucky(changes + add)) total += C[rem][add];
    }
    return total;
}

int main() {
    long long n;
    cin >> n;

    for (int i = 0; i <= MAX_LEN; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) {
            C[i][j] = min(CAP, C[i - 1][j - 1] + C[i - 1][j]);
        }
    }

    int len = 1;
    for (; len <= MAX_LEN; len++) {
        long long total = 2 * ways(len - 1, 0);
        if (total == 0) continue;
        if (n > total) {
            n -= total;
            continue;
        }
        break;
    }

    string res;
    int prev = 0, changes = 0;
    for (int pos = 0; pos < len; pos++) {
        int rem = len - pos - 1;
        for (int d = 4; d <= 7; d += 3) {
            int nc = changes;
            if (pos > 0 && d != prev) nc++;
            long long cnt = ways(rem, nc);
            if (n <= cnt) {
                res += char('0' + d);
                prev = d;
                changes = nc;
                break;
            }
            n -= cnt;
        }
    }
    cout << res << endl;
    return 0;
}
