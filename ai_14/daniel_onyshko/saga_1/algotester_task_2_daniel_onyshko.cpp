
// Algotester: Дракон і кросворд
#include <iostream>
using namespace std;

const int MAX = 100;

char grid[MAX][MAX + 1]; 

int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++)
        cin >> grid[i];

    string answer = "";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            bool repeat = false;

            for (int k = 0; k < m; k++)
            {
                if (k != j && grid[i][k] == grid[i][j])
                {
                    repeat = true;
                    break; 
                }
            }

            for (int k = 0; k < n && !repeat; k++)
            {
                if (k != i && grid[k][j] == grid[i][j])
                    repeat = true;
            }

            if (!repeat)
                answer += grid[i][j]; 
        }
    }

    cout << answer << endl;
    return 0;
}
