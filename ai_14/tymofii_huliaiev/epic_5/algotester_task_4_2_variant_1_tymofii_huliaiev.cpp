#include <iostream>
using namespace std;

int main()
{
    int a[1001];
    int n;
    int k;

    cin >> n;
    cin >> k;
    for(int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - 1 - i; j++)
        {
            if(a[j] > a[j + 1])
            {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }

    int b[1001];
    int szb = 0;
    for(int i = 0; i < n; i++)
    {
        if(i == 0 || a[i] != a[i - 1])
        {
            b[szb] = a[i];
            szb++;
        }
    }

    k = k % szb;

    cout << szb << "\n";

    for(int i = k; i < szb; i++)
    {
        cout << b[i] << " ";
    }

    for(int i = 0; i < k; i++)
    {
        cout << b[i] << " ";
    }
}