// Знайди паліндром
#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;
    int len = s.size();
    int best = 1;

    for (int c = 0; c < len; c++) {
        // Вимога: оператори break і continue. break припиняє перебір центрів, коли весь рядок уже є паліндромом, а continue пропускає центр парного паліндрома, якщо сусідні літери різні.
        if (best == len) {
            break;
        }
        int type = 0;
        // Вимога: цикл do while. Виконується щонайменше раз для непарного паліндрома (type = 0), а потім для парного (type = 1).
        do {
            int l = c;
            int r = c + type;
            if (r >= len || s[l] != s[r]) {
                type++;
                continue;
            }
            // Вимога: цикл while. Розширює паліндром від центру в обидва боки, поки літери зліва і справа збігаються.
            while (l >= 0 && r < len && s[l] == s[r]) {
                l--;
                r++;
            }
            if (r - l - 1 > best) {
                best = r - l - 1;
            }
            type++;
        } while (type < 2);
    }

    cout << best << endl;
    return 0;
}