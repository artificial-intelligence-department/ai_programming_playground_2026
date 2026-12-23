#include <iostream>
using namespace std;

void find(int i, int x, int arr[], int X, int &count)
{
    if (arr[x / 2] >= X)
    {
        count += x / 2;
        i = x / 2;
        return find(i + 1, x / 2, arr, X, count);
    }

    if (arr[i] >= X)
    {
        count++;

        return find(i + 1, x, arr, X, count);
    }

    return;
}

int main()
{
    int n;
    cin >> n;
    if (n < 1 || n > 2000)
    {
        return 0;
    }
    int X;
    cin >> X;
    if (n < 1 || n > 1000)
    {
        return 0;
    }
    int arr[2002];
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
        if (arr[i] < 1 || arr[i] > 1000)
        {
            return 0;
        }
    }
    arr[n + 1] = -1000;
    int num = -1;
    int count = 0;
    int weigh[1002];
    int last;
    find(0, n, arr, X, count);
    cout << count;
    return 0;
}