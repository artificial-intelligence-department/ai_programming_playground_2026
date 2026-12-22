#include <iostream>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    int odd[100005], even[100005]; // Критерій 6: одновимірний масив
    int o = 0, e = 0;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        if (x % 2 == 0) {
            even[e] = x;
            e++;
            continue; // Критерій 11: break і continue
        }

        odd[o] = x;
        o++;
    }

    if (o > e + 1 || e > o + 1) {
        cout << -1;
        return 0;
    }

    int oi = 0, ei = 0;

    bool startOdd = (o >= e);

    for (int i = 0; i < n; i++) {

        if (i % 2 == 0) {
            if (startOdd) {
                if (oi >= o) break;
                cout << odd[oi++] << " ";
            }
            else {
                if (ei >= e) break;
                cout << even[ei++] << " ";
            }

            continue;
        }

        if (startOdd) {
            if (ei >= e) break;
            cout << even[ei++] << " ";
        }
        else {
            if (oi >= o) break;
            cout << odd[oi++] << " ";
        }
    }

    return 0;
}