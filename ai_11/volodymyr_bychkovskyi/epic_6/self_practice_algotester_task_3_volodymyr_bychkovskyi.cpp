/*
Назва: Сервісний центр: черга ремонтів
Автор: Бичковський Володимир
Група: ШІ-11
*/
#include <iostream>

using namespace std;

const int MAXN = 200005;

struct Sequence {
    int n;
    long long h;
    int a[MAXN];
    int badDiff[MAXN];

    long long getMax(long long x, long long y) const {
        if (x > y) {
            return x;
        } else {
            return y;
        }
    }

    long long getMin(long long x, long long y) const {
        if (x < y) {
            return x;
        } else {
            return y;
        }
    }

    void read() {
        cin >> n >> h;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }
    }

    long long findMinMoves() {
        int windowsCount = n - h + 1;

        for (int i = 0; i <= windowsCount; ++i) {
            badDiff[i] = 0;
        }

        for (int j = 0; j < n; ++j) {
            long long minStart = getMax(0, j - h + 1);
            long long maxStart = getMin(windowsCount - 1, j);
            long long invalidFrom = j - a[j] + 2;

            long long L = getMax(minStart, invalidFrom);
            long long R = maxStart;

            if (L <= R) {
                badDiff[L]++;
                badDiff[R + 1]--;
            }
        }

        long long targetSum = h * (h + 1) / 2;

        long long currentSum = 0;
        for (int i = 0; i < h; ++i) {
            currentSum += a[i];
        }

        long long minMoves = -1;
        int invalidCount = 0;

        for (int i = 0; i < windowsCount; ++i) {
            invalidCount += badDiff[i];

            if (invalidCount == 0) {
                long long moves = targetSum - currentSum;
                if (minMoves == -1 || moves < minMoves) {
                    minMoves = moves;
                }
            }

            if (i + h < n) {
                currentSum += a[i + h] - a[i];
            }
        }

        return minMoves;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    Sequence seq;
    seq.read();
    cout << seq.findMinMoves() << "\n";

    return 0;
}