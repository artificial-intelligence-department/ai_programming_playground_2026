/*Self Practice Focus
Sofiia Chovhan AI 14*/
#include <iostream>
#include <algorithm>
#include <string>
#include <sstream>
#include <limits>
using namespace std;

const int MAX = 100005;

struct Query {
    int a, b;
    bool range;
};

Query queries[MAX];

int values[MAX];
int tree[MAX];
int k = 0;

void add(int i) {
    while (i <= k) {
        tree[i]++;
        i += i & (-i);
    }
}

int sum(int i) {
    int result = 0;

    while (i > 0) {
        result += tree[i];
        i -= i & (-i);
    }

    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < n; i++) {
        string line;
        getline(cin, line);

        istringstream ss(line);

        int a, b;

        if (!(ss >> a))
            return 0;

        if (ss >> b) {
            queries[i] = {a, b, true};
        } else {
            queries[i] = {a, 0, false};
            values[k++] = a;
        }
    }

    sort(values, values + k);

    k = unique(values, values + k) - values;

    for (int i = 0; i < n; i++) {
        int a = queries[i].a;
        int b = queries[i].b;

        if (!queries[i].range) {
            int pos = lower_bound(values, values + k, a)
                      - values + 1;

            add(pos);
        } 
        else if (a >= b) {
            cout << 0 << '\n';
        } 
        else {
            int l = upper_bound(values, values + k, a)
                    - values;

            int r = lower_bound(values, values + k, b)
                    - values;

            cout << sum(r) - sum(l) << '\n';
        }
    }

    return 0;
}