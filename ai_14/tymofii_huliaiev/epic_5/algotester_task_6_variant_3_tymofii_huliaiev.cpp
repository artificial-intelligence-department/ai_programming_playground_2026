#include <iostream>
using namespace std;

int main() 
{
    int n;
    cin >> n;

    char grid[10][10];
    for (int i = 1; i <= n; i++) 
    {
        for (int j = 1; j <= n; j++) 
        {
            cin >> grid[i][j];
        }
    }

    int q;
    cin >> q;

    for (int step = 0; step < q; step++) 
    {
        int x;
        int y;
        cin >> x >> y;

        if (grid[x][y] != '0') 
        {
            cout << 1 << "\n" << grid[x][y] << "\n";
            continue;
        }

        bool used[10] = {false};

        for (int i = 1; i <= n; i++) 
        {
            used[grid[x][i] - '0'] = true;
            used[grid[i][y] - '0'] = true;
        }

        int m = 0;
        for (int d = 1; d <= n; d++) 
        {
            if (!used[d]) 
            {
                m++;
            }
        }

        cout << m << "\n";

        if (m > 0) 
        {
            for (int d = 1; d <= n; d++) 
            {
                if (!used[d]) 
                {
                    cout << d << " ";
                }
            }
            cout << "\n";
        }
    }

    return 0;
}