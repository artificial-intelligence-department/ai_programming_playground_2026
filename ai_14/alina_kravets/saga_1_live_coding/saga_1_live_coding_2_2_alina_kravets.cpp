#include <iostream>

using namespace std;

const int MAX = 5000;

int findMin(int a[], int n, int l, int k)
{
    int min = a[l];
    for (int i = l; i < k; i++)
    {
        if (a[i] < min) min = a[i];
    }
    return min;
}

int main()
{
    int n = 0;
    int p[MAX] = {0};
    int sum = 0;
    int free = 0;

    cin >> n;
    if (n < 0 || n > 5000)
    {
        cout << "Wrong input" << endl;
        return 1;
    }
    for (int i = 0; i < n; i++)
    {
        cin >> p[i];
        if (p[i] < 0 || p[i] > 1000000)
        {
            cout << "Wrong input" << endl;
            return 1;
        }
        sum += p[i];
    }

    int j = 0;
    for (int i = 0; i < n/3; i++)
    {
        if (findMin(p, n, j, j+2) > 10000) free += 10000;
        else free += findMin(p, n, j, j+2);
        j += 3;
    }
    sum -= free;

    cout << sum << endl;
    cout << free << endl;

    return 0;
}