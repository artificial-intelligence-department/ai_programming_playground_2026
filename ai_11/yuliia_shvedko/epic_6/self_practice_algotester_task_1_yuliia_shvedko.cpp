#include <iostream>
using namespace std;

struct Cities
{
    int parent[100000];
    int size[100000];
};

int findParent(Cities &d, int x)
{
    if(d.parent[x] == x)
    return x;

    d.parent[x] = findParent(d, d.parent[x]);
    return d.parent[x];
}

bool unite(Cities &d, int a, int b)
{
    a = findParent(d, a);
    b = findParent(d, b);

    if(a == b)
    return false;

    if(d.size[a] < d.size[b])
    {
        int t = a;
        a = b;
        b = t;
    }
    d.parent[b] = a;
    d.size[a] += d.size[b];

    return true;
}

int main()
{
    int n, m;
    cin >> n >> m;

    Cities d;
    for(int i = 1; i <=n; i++)
    {
        d.parent[i] = i;
        d.size[i] = 1;
    }

    int c = n;
    for(int i = 0; i < m; i++)
    {
        int a, b;
        cin >> a >> b;

        if(unite(d, a, b))
        c--;
        cout << c << endl;
    }

    return 0;
}