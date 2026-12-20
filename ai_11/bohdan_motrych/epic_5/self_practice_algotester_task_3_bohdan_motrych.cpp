#include <iostream>
#include <string>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string t, s;
    cin >> t >> s;

    int n = t.size();
    int m = s.size();

    int count[30] = {};

    // Ініціалізація першого "вікна"
    for (int i = 0; i <= n - m; i++) {
        count[t[i] - 'a']++;
    }

    if (s.size() > t.size()) {
        cout << 0 << '\n';
        return 0;
    }

    long long ans = 0;

    for (int j = 0; j < m; j++) {

        ans += 1LL * (j + 1) * count[s[j] - 'a'];

        // Зсув "вікна"
        if (j < m - 1) {
            count[t[j] - 'a']--;
            count[t[j + n - m + 1] - 'a']++;
        }
    }

    cout << ans << '\n';

    return 0;
}
