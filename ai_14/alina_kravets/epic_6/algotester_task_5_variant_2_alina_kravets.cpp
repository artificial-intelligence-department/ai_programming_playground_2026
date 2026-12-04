/*Алготестер lab5v2
ШІ-14
Кравець Аліна*/
#include <iostream>

using namespace std;

const int MAX = 1000;

int main()
{
    int n = 0; 
    int m = 0;
    char cave[MAX][MAX] = {'\0'};

    cin >> n >> m;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> cave[i][j];
        }
    }

    for (int i = n - 1; i >= 0; i--)
    {
        for (int j = m - 1; j >= 0; j--)
        {
            if (cave[i][j] == 'S')
            {
                for (int k = i; k < n - 1; k++)
                {
                    if (cave[k + 1][j] == 'O')
                    {
                        cave[k][j] = 'O';
                        cave[k + 1][j] = 'S';
                    }
                    else break;
                }
            }
        }
    }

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