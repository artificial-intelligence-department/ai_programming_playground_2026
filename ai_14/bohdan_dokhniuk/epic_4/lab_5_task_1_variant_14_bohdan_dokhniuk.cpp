/*  
Lab 5 Task 1
Дохнюк Богдан 
ШІ-14
Варіант 14 
*/
#include <iostream>
using namespace std;

const int N = 4;

bool umova(int a[][N], int j)
{
    for (int i = 0; i < N; i++)
    {
        if (a[0][j] <= a[i][i]) return false;        
        if (a[0][j] <= a[i][N - 1 - i]) return false; 
    }
    return true;
}

long long dobutokStovpcia(int a[][N], int j)
{
    long long p = 1;
    for (int i = 0; i < N; i++)
        p *= a[i][j];
    return p;
}

long long dobutok(int a[][N])
{
    long long p = 1;
    for (int j = 0; j < N; j++)
        if (umova(a, j))
            p *= dobutokStovpcia(a, j);
    return p;
}

int main()
{
    int a[N][N] = {
        {1, 9, 8, 2},
        {3, 4, 5, 6},
        {7, 1, 2, 3},
        {4, 5, 6, 0}
    };

    cout << "Maтриця :"<<endl;
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            cout << a[i][j] << " ";
        cout << endl;
    }

    cout << "Добуток = " << dobutok(a) << endl;
    return 0;
}
