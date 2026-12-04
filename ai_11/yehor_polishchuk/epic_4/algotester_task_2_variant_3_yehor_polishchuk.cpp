#include <iostream>
using namespace std;

int a[1005];

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];

    int L = 1, R = n;
    while (true) {
        if (L == R) {
            cout << L << " " << R << "\nCollision\n";
            return 0;
        }
        if (L > R) {
            cout << L << " " << R << "\nMiss\n";
            return 0;
        }
        if (R == L + 1) {
            cout << L << " " << R << "\nStopped\n";
            return 0;
        }
        int nl = L + a[L];
        int nr = R - a[R];
        L = nl;
        R = nr;
    }
}