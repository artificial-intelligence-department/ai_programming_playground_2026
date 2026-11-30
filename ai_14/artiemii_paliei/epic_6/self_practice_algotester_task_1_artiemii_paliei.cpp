// Дороги та міста
#include <iostream>

struct Edge
{
    int v1;
    int v2;
};

struct Vertex
{
    int n = 0;
    int r = n;
};

int find(Vertex cities[], int v)
{
    if (cities[v].n == cities[v].r)
        return cities[v].n;

    return cities[v].r = find(cities, cities[v].r);
}

void unite(Vertex *city1, Vertex *city2, Vertex cities[], int &components)
{
    int r1 = find(cities, city1->n);
    int r2 = find(cities, city2->n);

    if (r1 != r2)
    {
        if (r1 < r2)
            cities[r2].r = r1;
        else
            cities[r1].r = r2;

        components--;
    }
}

int main()
{
    int n, m;
    std::cin >> n >> m;

    Vertex *cities = new Vertex[n + 1];
    Edge *roads = new Edge[m];

    int components = n;
    int *comp_array = new int[m];

    for (int i = 0; i < m; i++)
        std::cin >> roads[i].v1 >> roads[i].v2;

    for (int i = 0; i <= n; i++)
    {
        cities[i].n = i;
        cities[i].r = cities[i].n;
    }

    for (int i = 0; i < m; i++)
    {
        unite(&cities[roads[i].v1], &cities[roads[i].v2], cities, components);
        comp_array[i] = components;
    }

    for (int i = 0; i < m; i++)
        std::cout << comp_array[i] << std::endl;

    delete[] comp_array;
    delete[] cities;
    delete[] roads;
    return 0;
}