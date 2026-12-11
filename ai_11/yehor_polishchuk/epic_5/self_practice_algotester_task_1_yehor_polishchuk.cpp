//Заповніть сейф
#include <iostream>
using namespace std;

const int MAXN = 1000001;
int dilnyk[MAXN];

int main() {
    for (int i = 2; i < MAXN; i++) {
        if (dilnyk[i] == 0) {
            for (int j = i; j < MAXN; j += i)
                if (dilnyk[j] == 0) dilnyk[j] = i;
        }
    }

    int t;
    cin >> t;
    while (t--) {
        long long n, m;
        cin >> n >> m;
        long long L = n * m;

        if (n == 1 || m == 1) {
            if (L == 1) cout << 1 << "\n";
            else cout << L / dilnyk[L] << "\n";
            continue;
        }

        long long f[64];
        int cnt = 0;
        long long dveri[2] = {n, m};
        for (int idx = 0; idx < 2; idx++) {
            long long x = dveri[idx];
            while (x > 1) {
                f[cnt++] = dilnyk[x];
                x /= dilnyk[x];
            }
        }

        for (int i = 1; i < cnt; i++) {
            long long key = f[i];
            int j = i - 1;
            while (j >= 0 && f[j] > key) {
                f[j + 1] = f[j];
                j--;
            }
            f[j + 1] = key;
        }

        long long d = f[0] * f[1];

        for (int i = 0; i < cnt; i++) {
            if (f[i] > 3) {
                if (f[i] < d) d = f[i];
                break;
            }
        }

        cout << L / d << "\n";
    }
    return 0;
}