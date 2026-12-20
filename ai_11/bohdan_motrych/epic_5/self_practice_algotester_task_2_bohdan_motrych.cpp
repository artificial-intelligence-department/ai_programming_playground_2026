#include <iostream>
#include <string>
using namespace std;

const int MAXN = 400001;

int pi[MAXN];

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string s;
    cin >> s;

    int n = s.length();

    string t = "";

    for (int i = n - 1; i >= 0; i--) {
        t += s[i];
    }

    // Вставлення розділювача
    t += '#';
    t += s;

    int m = t.length();

    pi[0] = 0;

    for (int i = 1; i < m; i++) {
        int j = pi[i - 1];

        while (j > 0 && t[i] != t[j]) {
            j = pi[j - 1];
        }

        if (t[i] == t[j]) {
            j++;
        }

        pi[i] = j;
    }

    cout << n - pi[m - 1] << '\n';

    return 0;
}
