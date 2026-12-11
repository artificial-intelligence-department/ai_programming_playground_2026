/*
Гори акумуляторів, Момоток Артем, ШІ-13
*/
#include <iostream>
using namespace std;

bool up[100005];   // up[c] = true, якщо в стовпці c уже є піднятий елемент (або платформа)

int main() {
    int n;
    cin >> n;

    int x[100005];
    for (int i = 0; i < n; i++) cin >> x[i];

    int p;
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