#include <iostream>
using namespace std;
int main()
{
    int n;
    int m;
    cin >> n >> m;
    int x;
    int y;
    cin >> x >> y;
    int matrix1[n][m] = {0};
    int arrayDist[m] = {0};
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            matrix1[i - 1][j - 1] = abs(i- x);
        }
    }
    int matrix2[n][m] = {0};
     for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            matrix2[i - 1][j - 1] = abs(j- y);
        }
    }
    int finalmatrix[n][m] = {0};
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            finalmatrix[i][j] = matrix1[i][j] + matrix2[i][j];
        }
        
    }
    int maxInMatrix = finalmatrix[0][0];
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
           if (finalmatrix[i][j] > maxInMatrix)
           {
             maxInMatrix = finalmatrix[i][j];
           }
           
        }
    }
    finalmatrix[x - 1][y - 1] = maxInMatrix;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if(i == x - 1 && j == y - 1){
                cout << maxInMatrix << " ";
            }
            else{
                
            cout << maxInMatrix - finalmatrix[i][j] << " ";
            }
        }
        cout << endl;
    }
    
}