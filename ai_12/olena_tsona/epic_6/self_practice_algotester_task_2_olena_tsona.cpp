#include <iostream>
using namespace std;

int parent[100005];
int compSize[100005];

int findRoot(int v) {
    
    int root = v;
    while (parent[root] != root) {
        root = parent[root];
    }
    return root;
}

int main() {
    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        compSize[i] = 1;
    }

    int components = n;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        int rootA = findRoot(a);
        int rootB = findRoot(b);

        if (rootA != rootB) {
            
            parent[rootB] = rootA;
            compSize[rootA] += compSize[rootB];
            components--;
        }
        cout << components << '\n';
    }
    return 0;
}