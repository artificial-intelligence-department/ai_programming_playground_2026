#include <iostream>
#include <cmath>

using namespace std;

const int MAX = 1000;

int main()
{
    int n = 0;
    long p = 0;
    long x[MAX] = {0};
    long visit[MAX] = {0};
    long dist = 0;

    cin >> n >> p;
    if (n < 1 || n > MAX || p < 0 || p > 1000000)
    {
        cout << "Wrong input" << endl;
        return 1;
    }
    for (int i = 0; i < n; i++)
    {
        cin >> x[i];
        if (x[i] < 0 || x[i] > 1000000)
        {
            cout << "Wrong input" << endl;
            return 1;
        }
    }

    for (int i = 0; i < n; i++)
    {
        long min_x = i;
        for (int j = 0; j < n; j++)
        {
            bool visited = false;
            for (int k = 0; k < i; k++)
            {
                if (visit[k] == j + 1) visited = true;
            }
            if (visited) continue;
            if (abs(p - x[j]) < abs(p - x[min_x])) min_x = j;
        }
        visit[i] = min_x + 1;
        dist += abs(p - x[min_x]);
        p = x[min_x];
    }

    for (int i = 0; i < n; i++)
    {
        cout << visit[i] << " ";
    }
    cout << endl;
    cout << dist << endl;

    return 0;
}