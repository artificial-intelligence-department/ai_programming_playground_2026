#include <iostream>
using namespace std;

const int MAXN = 100005;

int parent[MAXN];
int sz[MAXN];

int findRoot(int v)
{
    if (parent[v] == v)
        return v;
    parent[v] = findRoot(parent[v]);
    return parent[v];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; i++)
    {
        parent[i] = i;
        sz[i] = 1;
    }

    int components = n;

    for (int i = 0; i < m; i++)
    {
        int a, b;
        cin >> a >> b;

        a = findRoot(a);
        b = findRoot(b);

        if (a != b)
        {
            if (sz[a] < sz[b])
                swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];
            components--;
        }

        cout << components << "\n";
    }

    return 0;
}