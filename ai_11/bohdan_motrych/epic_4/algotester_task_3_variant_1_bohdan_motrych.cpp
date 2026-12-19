
#include <iostream>
using namespace std;

int main() {
    int n, ans = 0;
    cin >> n;

    cin.ignore();

    string s;

    for (int i = 0; i < n; i++) {
        getline(cin, s);

        for (int j = 0; j < s.size(); j++) {
            if (s[j] == '#' && (j == 0 || s[j - 1] != '#')) {
                ans++;
            }
        }
    }

    cout << ans << '\n';

    return 0;
}
