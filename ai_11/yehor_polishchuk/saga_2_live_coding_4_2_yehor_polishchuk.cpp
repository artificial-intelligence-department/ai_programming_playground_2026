#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    int n;
    long long p;
    cin >> n >> p;

    int a[1000];

    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    bool visited[1000] = {false};
    int step = 0;
    int total = 0;
    int current =p;

    for (int step = 0; step < n; step++)
    {
        int nearest = -1;
        int minDist = 100000;
        for (int i = 0; i < n; i++)
        {
            if (!visited[i])
            {
                long long dist = abs(a[i] - current);

            if (dist < minDist)
            {
                minDist = dist;
                nearest = i;
            }
        }
    }

    visited[nearest] = true;

    cout << nearest + 1 << " ";

    total += minDist;
    current = a[nearest];
    }
    cout << endl << total;

    return 0;
}