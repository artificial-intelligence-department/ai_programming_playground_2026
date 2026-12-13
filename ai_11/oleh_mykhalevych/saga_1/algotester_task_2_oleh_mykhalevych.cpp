#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;

    long long sticks[100];
    for (int i = 0; i < n; i++) {
        cin >> sticks[i];
    }

    sort(sticks, sticks + n);

    long long s1 = sticks[0];
    long long bp = sticks[1];
    long long bq = 1;
    long long totalBreaks = 0;

    while (true) {
        long long denom = s1 * bq + bp;
        long long nextBp = bp;
        long long nextBq = bq;
        bool updated = false;
        totalBreaks = 0;

        for (int i = 1; i < n; i++) {
            long long k = (sticks[i] * bq) / denom + 1;
            totalBreaks += k - 1;
            // Критерій: умовні оператори та розгалуження - перевірка, чи новий відрізок менший за поточну межу b
            if (sticks[i] * nextBq < nextBp * k) {
                nextBp = sticks[i];
                nextBq = k;
                updated = true;
            }
        }

        if (!updated) {
            break;
        }
        bp = nextBp;
        bq = nextBq;
    }

    cout << totalBreaks << endl;
    return 0;
}
