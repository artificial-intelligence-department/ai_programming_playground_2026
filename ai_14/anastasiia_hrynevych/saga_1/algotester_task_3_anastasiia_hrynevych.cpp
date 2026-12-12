#include <iostream>

using namespace std;

const int MAX_N = 100005;
const int MAX_EDGES = 200010;

// Критерій 6: одновимірний масив (зберігає індекси перших ребер для кожної вершини графа)
int head[MAX_N];
int to[MAX_EDGES];
int nextEdge[MAX_EDGES];
int edgeCount = 0;

int degree[MAX_N];   
bool removed[MAX_N];    

// Критерій 13: параметри та аргументи функції (передають номери суміжних кімнат u та v для побудови графа)
void addDirectedEdge(int u, int v) {
    to[edgeCount] = v;
    nextEdge[edgeCount] = head[u];
    head[u] = edgeCount;
    edgeCount++;
}

void pruneLeaf(int v) {
    removed[v] = true;

    for (int e = head[v]; e != -1; e = nextEdge[e]) {
        int neighbor = to[e];
        if (removed[neighbor]) {
            continue;
        }

        degree[neighbor]--;
        
        if (degree[neighbor] == 1) {
            pruneLeaf(neighbor);
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;
    for (int i = 1; i <= n; i++) {
        head[i] = -1;
        degree[i] = 0;
        removed[i] = false;
    }
    for (int i = 0; i < n; i++) {
        int u, v;
        cin >> u >> v;
        addDirectedEdge(u, v);
        addDirectedEdge(v, u);
        degree[u]++;
        degree[v]++;
    }
    for (int i = 1; i <= n; i++) {
        if (!removed[i] && degree[i] == 1) {
            pruneLeaf(i);
        }
    }
    int cycleCount = 0;
    for (int i = 1; i <= n; i++) {
        if (!removed[i]) {
            cycleCount++;
        }
    }
    cout << cycleCount << "\n";
    bool first = true;
    for (int i = 1; i <= n; i++) {
        if (!removed[i]) {
            if (!first) cout << " ";
            cout << i;
            first = false;
        }
    }
    cout << "\n";

    return 0;
}