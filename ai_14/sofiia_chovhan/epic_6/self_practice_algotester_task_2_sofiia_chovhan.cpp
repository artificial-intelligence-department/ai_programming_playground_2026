/*Self Practice Brackets and the Nobel Prize
Sofiia Chovhan AI 14*/
#include <iostream>
#include <string>
#include <stack>
using namespace std;

string s;
int pairs[256];
bool used[256];

void solve(int l, int r) {
    // Спочатку квадратні дужки
    for (int i = l; i <= r; i++) {
        if (s[i] == '[' && !used[i]) {
            solve(i + 1, pairs[i] - 1);

            cout << i + 1 << " " << pairs[i] + 1 << '\n';

            used[i] = true;
            i = pairs[i];
        }
    }

    // Потім круглі дужки
    for (int i = l; i <= r; i++) {
        if (s[i] == '(' && !used[i]) {
            solve(i + 1, pairs[i] - 1);

            cout << i + 1 << " " << pairs[i] + 1 << '\n';

            used[i] = true;
            i = pairs[i];
        }
    }
}

int main() {
    getline(cin, s);

    stack<int> st;

    for (int i = 0; i < s.size(); i++) {

        if (s[i] == '(' || s[i] == '[') {
            st.push(i);
        }

        else if (s[i] == ')' || s[i] == ']') {

            if (st.empty()) {
                cout << "NO\n";
                return 0;
            }

            int j = st.top();
            st.pop();

            if ((s[j] == '(' && s[i] != ')') ||
                (s[j] == '[' && s[i] != ']')) {
                cout << "NO\n";
                return 0;
            }

            pairs[j] = i;
        }
    }

    if (!st.empty()) {
        cout << "NO\n";
        return 0;
    }

    cout << "YES\n";

    solve(0, (int)s.size() - 1);

    return 0;
}
