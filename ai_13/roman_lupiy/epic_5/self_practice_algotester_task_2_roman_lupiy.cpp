// Self Practice Task 2 - «Буквозабирання»
#include <iostream>

using namespace std;

const int MAXLEN = 500005;

char text[MAXLEN];
char target[MAXLEN];

// Довжина рядка
int length(const char *s) {
    int len = 0;
    while (s[len] != '\0') ++len;
    return len;
}

// Чи збігається фрагмент text[start .. start+m-1] з target
bool equalAt(const char *s, int start, const char *t, int m) {
    for (int i = 0; i < m; ++i)
        if (s[start + i] != t[i]) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tests;
    if (!(cin >> tests)) return 0;

    while (tests--) {
        if (!(cin >> text >> target)) break;

        int n = length(text);
        int m = length(target);
        int moves = n - m;                // скільки символів буде забрано

        int mid = moves / 2;
        bool sergeiWins;
        if (moves == 0) {
            sergeiWins = equalAt(text, 0, target, m);
        } else if (moves % 2 == 0) {
            // Останнім ходить Сірожа: йому досить центрального фрагмента
            // або обох сусідніх із ним
            sergeiWins = equalAt(text, mid, target, m) ||
                         (equalAt(text, mid - 1, target, m) &&
                          equalAt(text, mid + 1, target, m));
        } else {
            // Останнім ходить Ларрі: Сірожі потрібні обидва центральні фрагменти
            sergeiWins = equalAt(text, mid, target, m) &&
                         equalAt(text, mid + 1, target, m);
        }

        cout << (sergeiWins ? "Sergei" : "Larry") << '\n';
    }
    return 0;
}