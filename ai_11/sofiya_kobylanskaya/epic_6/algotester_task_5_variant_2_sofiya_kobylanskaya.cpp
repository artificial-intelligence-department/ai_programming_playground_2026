#include <iostream>
using namespace std;

int main()
{
    int n, m;
    cin >> n >> m;

    char cave[1000][1000];

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> cave[i][j];
        }
    }

    for (int j = 0; j < m; j++)
    {
        int bottom = n - 1;

        for (int i = n - 1; i >= 0; i--)
        {
            if (cave[i][j] == 'X')
            {
                bottom = i - 1;
            }
            else if (cave[i][j] == 'S')
            {
                cave[i][j] = 'O';
                cave[bottom][j] = 'S';
                bottom--;
            }
        }
    }
    cout << endl;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cout << cave[i][j];
        }
        cout << endl;
    }

    return 0;
}