//Літня школа
#include <iostream>

using namespace std;

struct Team {
    int members;
};

int main() {
    int n, k;
    cin >> n >> k;

    if (n < k || n > 3 * k) {
        cout << "Impossible";
        return 0;
    }

    Team teams[100];
    for (int i = 0; i < k; ++i) {
        teams[i].members = 1;
    }

    int extra = n - k;
    int i = 0;
    while (extra > 0) {
        if (teams[i].members < 3) {
            teams[i].members++;
            extra--;
        }
        i = (i + 1) % k;
    }

    for (int j = 0; j < k; ++j) {
        if (j > 0) {
            cout << ' ';
        }
        cout << teams[j].members;
    }
}