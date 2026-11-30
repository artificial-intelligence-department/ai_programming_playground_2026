#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<int>> g(n + 1);
    vector<char> isFriend(n + 1, 0);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if (u == 1) isFriend[v] = 1;
        if (v == 1) isFriend[u] = 1;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<char> vis(n + 1, 0);
    vector<int> q;
    q.reserve(n);

    for (int i = 0; i < k; i++) {
        int s;
        cin >> s;
        if (s != 1 && !vis[s]) {
            vis[s] = 1;
            q.push_back(s);
        }
    }

    for (size_t head = 0; head < q.size(); head++) {
        int v = q[head];
        for (int to : g[v]) {
            if (to == 1 || vis[to]) continue;
            vis[to] = 1;
            q.push_back(to);
        }
    }

    vector<int> res;
    for (int i = 2; i <= n; i++)
        if (isFriend[i] && vis[i]) res.push_back(i);

    cout << res.size() << "\n";
    for (size_t i = 0; i < res.size(); i++) {
        if (i) cout << " ";
        cout << res[i];
    }
    cout << "\n";
    return 0;
}