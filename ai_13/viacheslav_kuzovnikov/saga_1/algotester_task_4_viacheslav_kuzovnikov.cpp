/*
Реп'яховірус. Повернення
Кузовніков В'ячеслав
Ші-13
*/

#include <iostream>
#include <string>

using namespace std;


const int MAXN = 100005;


int bit[MAXN];
int ans[MAXN];
int cnt[26], ptr[26];
bool kept[MAXN];


int char_pos[26][MAXN];

void add(int idx, int delta, int n) {
    while (idx <= n) {
        bit[idx] += delta;
        idx += idx & -idx;
    }
}

int query(int idx) {
    int sum = 0;
    while (idx > 0) {
        sum += bit[idx];
        idx -= idx & -idx;
    }
    return sum;
}

int main() {

    string s, t;
    if (!(cin >> s >> t)) return 0;


    int n = s.length();

    for (int i = 1; i <= n; ++i) {
        bit[i] = i & -i;
    }

    for (int i = 0; i < n; ++i) {
        int c = s[i] - 'a';
        char_pos[c][cnt[c]++] = i + 1;
    }


    int matched = 0, s_idx = 0;
    for (int i = 0; i < n; ++i) {
        while (s_idx < n && s[s_idx] != t[i]) {
            s_idx++;
        }
        // Умовний оператор 
        if (s_idx == n) break;
        kept[s_idx + 1] = true;
        matched++;
        s_idx++;
    }

    int k = 0;
    for (int i = matched; i < n; ++i) {
        int c = t[i] - 'a';
        while (kept[char_pos[c][ptr[c]]]) {
            ptr[c]++;
        }
        int orig_pos = char_pos[c][ptr[c]++];
        ans[k++] = query(orig_pos);
        add(orig_pos, -1, n);
    }

    cout << k << "\n";
    for (int i = 0; i < k; ++i) {
        cout << ans[i] << (i + 1 == k ? "" : " ");
    }
    cout << "\n";

    return 0;
}