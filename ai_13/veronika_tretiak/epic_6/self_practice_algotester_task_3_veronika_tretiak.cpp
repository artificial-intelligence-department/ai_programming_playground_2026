/*
Задача: Гори акумуляторів
*/
#include <iostream>
using namespace std;

int main() {
    int n, p, x[100001];
    bool up[100002] = {};

    cin >> n;
    for (int i = 0; i < n; i++) cin >> x[i];
    cin >> p;

    up[p] = true;

    int ans = 0;

    for (int i = 0; i < n; i++) {
        if (up[x[i]] || up[x[i] + 1]) {
            ans++;
            up[x[i]] = true;
            up[x[i] + 1] = true;
        }
    }

    cout << ans << '\n';
    return 0;
}