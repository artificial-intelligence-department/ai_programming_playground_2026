#include <iostream>
using namespace std;

struct City
{
    int parent;
};

int findRoot(City *cities, int v)
{
    if (cities[v].parent == v)
    {
        return v;
    }

    cities[v].parent = findRoot(cities, cities[v].parent);

    return cities[v].parent;
}

bool connectCities(City *cities, int a, int b)
{
    int rootA = findRoot(cities, a);
    int rootB = findRoot(cities, b);

    if (rootA == rootB)
    {
        return false;
    }

    cities[rootB].parent = rootA;

    return true;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    City *cities = new City[n + 1];

    for (int i = 1; i <= n; i++)
    {
        cities[i].parent = i;
    }

    int groups = n;

    for (int i = 0; i < m; i++)
    {
        int a, b;
        cin >> a >> b;

        if (connectCities(cities, a, b))
        {
            groups--;
        }

        cout << groups << '\n';
    }

    delete[] cities;

    return 0;
}