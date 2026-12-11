#include <cstring>
#include <iostream>

using namespace std;

int main() {
    char s[1005];
    cin >> s;

    int n = (int)strlen(s);
    bool first = true;

    // Оператори continue і break — continue пропускає секції без робочого місця 'W', а break зупиняє пошук після знаходження найближчого 'C'
    for (int i = 0; i < n; i++) {
        if (s[i] != 'W') {
            continue;
        }

        int bestDist = n;
        for (int d = 1; d < n; d++) {
            if ((i - d >= 0 && s[i - d] == 'C') || (i + d < n && s[i + d] == 'C')) {
                bestDist = d;
                break;
            }
        }

        if (!first) {
            cout << " ";
        }
        cout << bestDist;
        first = false;
    }

    cout << endl;

    return 0;
}
