#include <cstdio>
using namespace std;
int main() {
    int n, m;
    scanf("%d %d\n", &n, &m);
    int **array = new int*[n];
    for (int i = 0; i < m; i++)
    {
        array[i] = new int[m];
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            scanf("%d ", array[i][j]);
        }
    }
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            sum += array[n][j];
        }
    }
    for (int i = 0; i < m; i++)
    {
        delete[] array[i];
    }
    delete[] array;
    array = nullptr;
    return 0;
}