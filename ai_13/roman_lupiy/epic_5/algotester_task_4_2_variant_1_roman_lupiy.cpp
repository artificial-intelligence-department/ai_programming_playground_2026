#include <iostream>

using namespace std;

const int MAXV = 100;

int minInt(int x, int y) { return x < y ? x : y; }
int maxInt(int x, int y) { return x > y ? x : y; }

// Виводить результат, заданий таблицею частот: розмір і елементи за зростанням
void printSet(const int cnt[]) {
    int total = 0;
    for (int v = 1; v <= MAXV; ++v) total += cnt[v];

    cout << total << "\n";
    bool first = true;
    for (int v = 1; v <= MAXV; ++v) {
        for (int k = 0; k < cnt[v]; ++k) {
            if (!first) cout << " ";
            cout << v;
            first = false;
        }
    }
    cout << "\n";
}

int main() {
    int cntA[MAXV + 1] = {0};
    int cntB[MAXV + 1] = {0};
    int r[MAXV + 1];
    int n = 0, m = 0, x = 0;

    cin >> n;
    for (int i = 0; i < n; ++i) { cin >> x; ++cntA[x]; }
    cin >> m;
    for (int i = 0; i < m; ++i) { cin >> x; ++cntB[x]; }

    // 1. N - M
    for (int v = 1; v <= MAXV; ++v) r[v] = maxInt(cntA[v] - cntB[v], 0);
    printSet(r); cout << "\n";

    // 2. M - N
    for (int v = 1; v <= MAXV; ++v) r[v] = maxInt(cntB[v] - cntA[v], 0);
    printSet(r); cout << "\n";

    // 3. Перетин
    for (int v = 1; v <= MAXV; ++v) r[v] = minInt(cntA[v], cntB[v]);
    printSet(r); cout << "\n";

    // 4. Об'єднання
    for (int v = 1; v <= MAXV; ++v) r[v] = maxInt(cntA[v], cntB[v]);
    printSet(r); cout << "\n";

    // 5. Симетрична різниця
    for (int v = 1; v <= MAXV; ++v) {
        int d = cntA[v] - cntB[v];
        r[v] = d > 0 ? d : -d;
    }
    printSet(r);

    return 0;
}
