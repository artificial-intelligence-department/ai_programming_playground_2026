#include <iostream>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    if (n < k || n > 3 * k) {
        cout << "Impossible" << endl;
        return 0;
    }

    int teams[100];
    for (int i = 0; i < k; i++) {
        teams[i] = 1;
    }

    int extra = n - k;

    while (extra > 0) {
        for (int i = 0; i < k; i++) {
            // 11. Оператори break і continue використані для зупинки циклу, коли не залишилось студентів, та пропуску команд із 3 учасників
            if (extra == 0) {
                break;
            }
            if (teams[i] == 3) {
                continue;
            }
            teams[i]++;
            extra--;
        }
    }

    for (int i = 0; i < k; i++) {
        cout << teams[i];
        if (i < k - 1) {
            cout << " ";
        }
    }
    cout << endl;

    return 0;
}
