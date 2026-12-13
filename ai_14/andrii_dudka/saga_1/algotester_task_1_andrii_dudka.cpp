#include <iostream>

using namespace std;

const int MAX_SIZE = 1000;

// Критерій: двовимірний масив для таблиці чисел n x m
int table[MAX_SIZE][MAX_SIZE];

int main()
{
    int n, m;
    cin >> n >> m;
    if (cin.fail() || n < 1 || m < 1 || n > MAX_SIZE || m > MAX_SIZE)
    {
        cout << "Error: invalid table size" << endl;
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> table[i][j];
        }
    }

    int answer = 0;
    for (int j = 0; j < m; j++)
    {
        int columnMax = table[0][j];
        for (int i = 1; i < n; i++)
        {
            if (table[i][j] > columnMax)
            {
                columnMax = table[i][j];
            }
        }
        if (j == 0 || columnMax < answer)
        {
            answer = columnMax;
        }
    }

    cout << answer << endl;
    return 0;
}
