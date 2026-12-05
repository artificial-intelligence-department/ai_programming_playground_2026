#include <iostream>
using namespace std;

const int MAX_T = 100000;
int cnt[MAX_T + 1];

//Критерій 12: в коді використано рекурсивну функцію
int findType(const int* counts, int left, int right, int k) {
    if (left == right) {
        return counts[left] >= k ? left : 0;
    }
    int mid = (left + right) / 2;
    int found = findType(counts, left, mid, k);
    if (found != 0) {
        return found;
    }
    return findType(counts, mid + 1, right, k);
}

int main() {
    int n, k;
    cin >> n >> k;
    for (int i = 0; i < n; i++) {
        int t;
        cin >> t;
        cnt[t]++;
    }

    int best = findType(cnt, 1, MAX_T, k);
    if (best == 0) {
        cout << "Oh sh*t" << endl;
        return 0;
    }

    for (int i = 0; i < cnt[best]; i++) {
        cout << best << " ";
    }
    for (int type = 1; type <= MAX_T; type++) {
        if (type == best) continue;
        for (int i = 0; i < cnt[type]; i++) {
            cout << type << " ";
        }
    }
    cout << endl;
    return 0;
}