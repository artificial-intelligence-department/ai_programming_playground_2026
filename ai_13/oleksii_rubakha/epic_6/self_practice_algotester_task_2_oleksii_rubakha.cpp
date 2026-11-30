#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Pair {
    int open, close;
    bool square;
    bool done;
};

vector<Pair> p;

void eval(int i) {
    // спочатку квадратні всередині, потім круглі
    for (int type = 1; type >= 0; type--) {
        for (int j = 0; j < (int)p.size(); j++) {
            if (p[j].done) continue;
            if ((p[j].square ? 1 : 0) != type) continue;
            if (p[j].open > p[i].open && p[j].close < p[i].close)
                eval(j);
        }
    }
    p[i].done = true;
    cout << p[i].open << " " << p[i].close << "\n";
}

int main() {
    string s;
    getline(cin, s);

    vector<pair<char, int>> st;
    bool ok = true;

    for (int i = 0; i < (int)s.size() && ok; i++) {
        char c = s[i];
        if (c == '(' || c == '[') {
            st.push_back({c, i + 1});
        } else if (c == ')' || c == ']') {
            if (st.empty()) { ok = false; break; }
            char o = st.back().first;
            if ((c == ')' && o != '(') || (c == ']' && o != '[')) {
                ok = false;
                break;
            }
            p.push_back({st.back().second, i + 1, c == ']', false});
            st.pop_back();
        }
    }
    if (!st.empty()) ok = false;

    if (!ok) {
        cout << "NO\n";
        return 0;
    }

    sort(p.begin(), p.end(), [](const Pair& a, const Pair& b) {
        return a.open < b.open;
    });

    cout << "YES\n";
    for (int type = 1; type >= 0; type--) {
        for (int i = 0; i < (int)p.size(); i++) {
            if (!p[i].done && (p[i].square ? 1 : 0) == type)
                eval(i);
        }
    }
    return 0;
}