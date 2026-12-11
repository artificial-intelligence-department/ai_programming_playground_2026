// Algotester: Зеник і дерево 
#include <iostream>

using namespace std;

const int MAXN = 100005;
int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], edge_cnt = 0;
int sz[MAXN], depth[MAXN];
long long total_depth = 0;

void add_edge(int u, int v) {
    to[++edge_cnt] = v;
    nxt[edge_cnt] = head[u];
    head[u] = edge_cnt;
}

void dfs(int u, int p, int d) {
    depth[u] = d;
    total_depth += d;
    sz[u] = 1;
    for (int e = head[u]; e != 0; e = nxt[e]) {
        int v = to[e];
        if (v != p) {
            dfs(v, u, d + 1);
            sz[u] += sz[v];
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        add_edge(u, v);
        add_edge(v, u);
    }

    dfs(1, 0, 0);

    long long min_delta = 0;
    for (int u = 2; u <= n; ++u) {
        long long delta = 1LL * sz[u] * (1 - depth[u]);
        if (delta < min_delta) {
            min_delta = delta;
        }
    }

    cout << total_depth + min_delta << "\n";
    return 0;
}