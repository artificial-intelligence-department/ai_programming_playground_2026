/*
    Гори акумуляторів, Нагірний Назарій, ШІ-13
*/
#include <iostream>

using namespace std;

int x[100005];

int main() {
    int n, p;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> x[i];
    cin >> p;

    int L = p, R = p, ans = 0;

    for (int i = 0; i < n; i++) {
        if (x[i] <= R && x[i] + 1 >= L) {
            ans++;
            if (x[i] < L) L = x[i];
            if (x[i] + 1 > R) R = x[i] + 1;
        }
    }

    cout << ans << "\n";
}