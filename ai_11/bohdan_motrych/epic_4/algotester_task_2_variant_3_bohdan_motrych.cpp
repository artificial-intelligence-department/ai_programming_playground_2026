
#include <iostream>
using namespace std;

const int MAX = 100;

int main() {
    int n;
    cin >> n;

    int a[MAX];

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    int l = 1;
    int r = n;

    while (true) {
        if (l == r) {
            cout << l << " " << r << '\n';
            cout << "Collision\n";
            break;
        }

        if (l > r) {
            cout << l << " " << r << '\n';
            cout << "Miss\n";
            break;
        }

        if (r == l + 1) {
            cout << l << " " << r << '\n';
            cout << "Stopped\n";
            break;
        }

        int newL = l + a[l];
        int newR = r - a[r];

        l = newL;
        r = newR;
    }

    return 0;
}
