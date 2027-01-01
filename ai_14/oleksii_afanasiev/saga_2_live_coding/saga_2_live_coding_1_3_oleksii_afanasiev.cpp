#include <cstdio>
using namespace std;

void findMax(int** arr, int rows, int cols, int &row, int &col)
{
    int max = -1;

    for(int i = 0; i < rows; i++)
    {
        for(int j = 0; j < cols; j++)
        {
            if(arr[i][j] > max)
            {
                max = arr[i][j];
                row = i;
                col = j;
            }
        }
    }
}

int main()
{
    int n, m;
    if(scanf("%d %d", &n, &m) != 2) return 1;
    if(n < 1 || n > 100 || m < 1 || m > 100) return 1;

    int** grid = new int*[n];
    for(int i = 0; i < n; i++)
    {
        grid[i] = new int[m];
        for(int j = 0; j < m; j++)
        {
            if(scanf("%d", &grid[i][j]) != 1) return 1;
            if(grid[i][j] < 0 || grid[i][j] > 1000) return 1;
        }
    }

    int count_free = 0;

    for(int i = 0; i < n; i++)
    {
        int goods = 0;
        for(int j = 0; j < m; j++)
        {
            goods += grid[i][j];
            if(grid[i][j] == 0) count_free++;
        }
        printf("%d ", goods);
    }

    printf("\n");
    printf("%d\n", count_free);

    int row, col;

    findMax(grid, n, m, row, col);
    printf("%d %d\n", row + 1, col + 1);

    int count_cols = 0;

    for(int j = 0; j < m; j++)
    {
        bool flag = true;
        for(int i = 0; i < n; i++)
        {
            if(grid[i][j] == 0)
            {
                flag = false;
                break;
            }
        }
        if(flag) count_cols++;
    }

    printf("%d\n", count_cols);

    for(int i = 0; i < n; i++)
    {
        delete[] grid[i];
    }
    delete[] grid;
}