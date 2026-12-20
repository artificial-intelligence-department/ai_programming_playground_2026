/*
    lab 5 v25
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
using namespace std;

int find(int arr[], int n, int m, int x)
{
    for (int r = 0; r < n; r++)
    {
        for (int j = 0; j < m; j++)
        {
            if (arr[r * m + j] == x)
            {
                return r;
            } 
        }
            
    }
}

int restore(int arr[], int n, int m, int **res)
{
    for (int i = 0; i < n; i++)
    {
        int x = arr[n * m + i];
        int r = find(arr, n, m, x);
        for (int j = 0; j < m; j++)
        {
            res[i][j] = arr[r * m + j];
        }
    }
    return 1;
}

int main()
{
    int n, m;
    cout << "Введіть кількість рядків n і стовпців m: ";
    cin >> n >> m;

    int total = 2 * n * m;
    int *arr = new int[total];
    int **res = new int*[n];
    for (int i = 0; i < n; i++)
    {
        res[i] = new int[m];
    }
    cout << "Введіть " << total << " елементів одновимірного масиву" << endl;
    for (int i = 0; i < total; i++)
    {
        cin >> arr[i];
    }
    if (restore(arr, n, m, res))
    {
        cout << "Відновлений двовимірний масив: " << endl;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                cout << res[i][j] << "\t";
            }
            cout << endl;
        }
    }

    delete[] arr;
    delete[] res;

    return 0;
}