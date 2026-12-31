#include <iostream>
using namespace std;

void d (int days[30], int a, int b, int M, int n) {
    if (b == n) return;
    if ((a + days[b]) > M) {
        for (int i = b + 1; i < n; i++) {
            days[i] = M;
        }
        return;
    }
    days[b + 1] = a + days[b];
    d (days, days[b], b + 1, M, n);
}

int main() {
    int a, b, M, n;
    cin >> a >> b >> M >> n;
    if (cin.fail() || a < 1 || a > 1000 || b < 1 || b > 1000 || M < 1 || M > 1000 || n < 1 || n > 30) {
        cout << "Incorrect input." << endl;
        return 0;
    }
    int days[30];
    days[0] = a;
    days[1] = b;
    d (days, a, 1, M, n);
    cout << days[n - 1] << endl;
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += days[i];
    }
    cout << sum << endl;
    int index = 0;
    bool q = false;
    for (int i = 0; i < n; i++) {
        if (days[i] == M) {
            q = true;
            index = i;
            break;
        }
    }
    if (q) cout << index + 1 << endl;
    else cout << "0" << endl;
    return 0;
}