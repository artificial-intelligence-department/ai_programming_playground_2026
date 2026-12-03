#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    int n, m;
    cin >> n >> m;

    vector<string> grid(n);
    for (int i = 0; i < n; i++)
    {
        cin >> grid[i];
    }

    for (int col = 0; col < m; col++)
    {
        int emptyRow = n - 1;
        for (int row = n - 1; row >= 0; row--)
        {
            if (grid[row][col] == 'X')
            {
                emptyRow = row - 1;
            }
            else if (grid[row][col] == 'S')
            {
                grid[row][col] = 'O';
                grid[emptyRow][col] = 'S';
                emptyRow--;
            }
        }
    }

    for (int i = 0; i < n; i++)
    {
        cout << grid[i] << '\n';
    }

    return 0;
}