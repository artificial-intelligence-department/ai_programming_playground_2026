/*
    Розрахункова робота. Алготестер завдання 1. Робот
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
using namespace std;

// 7. в коді використаний двовимірний масив - reachable[x][y] показує, чи може робот пройти через точку (x, y)
bool reachable[1001][1001];

int main() {
    char s[1001];
    int x;
    int y;
    cin >> s;
    cin >> x >> y;

    int rCount = 0;
    int uCount = 0;
    for (int i = 0; s[i] != '\0'; ++i) {
        if (s[i] == 'R') {
            ++rCount;
        }
        else {
            ++uCount;
        }
    }

    reachable[0][0] = 1;
    for (int i = 0; i <= rCount; ++i) {
        for (int j = 0; j <= uCount; ++j) {
            if (i > 0 and reachable[i-1][j]) {
                reachable[i][j] = 1;
            }
            if (j > 0 and reachable[i][j-1]) {
                reachable[i][j] = 1;
            }
        }
    }

    if (reachable[x][y]) {
        cout << "YES\n";
    }
    else {
        cout << "NO\n";
    }
    return 0;
}