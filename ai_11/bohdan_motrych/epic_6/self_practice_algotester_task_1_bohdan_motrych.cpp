#include <iostream>
#include <iomanip>

using namespace std;

const int INF = 1000000000;
const int MAXN = 105;
const int MAXM = 205;

struct Edge {
    int u, v, w;
    bool unknown;
};

Edge e[MAXM];

int n, m, target;
int dist[MAXN];
bool used[MAXN];

int dijkstra() {
    int g[MAXN][MAXN];

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            g[i][j] = INF;
        }
    }

    for (int i = 0; i < m; i++) {
        int u = e[i].u;
        int v = e[i].v;
        int w = e[i].w;

        if (w < g[u][v]) {
            g[u][v] = w;
            g[v][u] = w;
        }
    }

    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
        used[i] = false;
    }

    dist[1] = 0;

    for (int step = 1; step <= n; step++) {
        int v = -1;

        for (int i = 1; i <= n; i++) {
            if (!used[i] && (v == -1 || dist[i] < dist[v])) {
                v = i;
            }
        }

        if (v == -1 || dist[v] == INF)
            break;

        used[v] = true;

        for (int to = 1; to <= n; to++) {
            if (g[v][to] != INF) {
                if (dist[to] > dist[v] + g[v][to]) {
                    dist[to] = dist[v] + g[v][to];
                }
            }
        }
    }

    return dist[n];
}

int main() {
    cin >> n >> m >> target;

    for (int i = 0; i < m; i++) {
        cin >> e[i].u >> e[i].v >> e[i].w;

        e[i].unknown = (e[i].w == -1);

        if (e[i].unknown) {
            e[i].w = 200;
        }
    }

    // Перевіряємо відстань, коли всі невідомі ребра мають максимальну вагу.
    int d = dijkstra();

    if (d < target) {
        cout << -1 << '\n';
        return 0;
    }

    if (d == target) {
        for (int i = 0; i < m; i++) {
            cout << e[i].w << '\n';
        }
        return 0;
    }

    // По черзі зменшуємо ваги невідомих ребер.
    for (int i = 0; i < m; i++) {
        if (!e[i].unknown)
            continue;

        e[i].w = 1;

        d = dijkstra();

        if (d <= target) {
            e[i].w += target - d;

            for (int j = 0; j < m; j++) {
                cout << e[j].w << '\n';
            }

            return 0;
        }
    }

    cout << -1 << '\n';

    return 0;
}