#include <iostream>
#include <cmath>
using namespace std;

const int MAX_N = 100000;

struct Info {
    int sevens;
    int blocks;
};

int a[MAX_N];

int pairSum[2][2] = {{8, 11}, {11, 14}};

// 12. Рекурсивна функція рахує сімки, ділячи масив навпіл
int countSevens(const int *p, int len) {
    if (len == 1) return *p == 7;
    int half = len / 2;
    return countSevens(p, half) + countSevens(p + half, len - half);
}

int main() {
    int n;

    do {
        if (!(cin >> n)) return 0;
    } while (n < 3 || n > MAX_N);

    for (int i = 0; i < n; i++) cin >> a[i];

    Info info = {0, 0};
    info.sevens = countSevens(a, n);

    long long happy = (long long)pairSum[0][0] * (n - 2);

    if (info.sevens > 0) {
        int first = 0;
        while (a[first] != 7) first++;
        int last = n - 1;
        while (a[last] != 7) last--;

        if (first > 0) info.blocks += first - 1;
        if (last < n - 1) info.blocks += n - 2 - last;

        int k = 0;
        for (int i = first + 1; i <= last; i++) {
            if (a[i] == 4) {
                k++;
                continue;
            }
            if (k > 0) info.blocks += k + 1;
            k = 0;
            if (i == last) break;
        }

        int ends = (a[0] == 7) + (a[n - 1] == 7);
        int rest = 2 * info.sevens - (ends == 2 ? 4 : 3);
        rest = (int)fmax(rest, 0);

        happy += 3LL * (info.blocks + rest);
    }

    cout << happy << endl;

    double average = (double)happy / (n - 2);
    float share = (float)info.sevens / n;

    cerr << "Average: " << average << endl;
    cerr << "Share of sevens: " << share << endl;

    return 0;
}