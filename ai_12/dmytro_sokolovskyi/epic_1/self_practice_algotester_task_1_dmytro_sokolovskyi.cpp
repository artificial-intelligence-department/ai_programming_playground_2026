#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
    int n , x = 0;
    cin >> n;
    int a[100];
    int b[100];
    for(int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    for(int i = 0; i < n; i++)
    {
        b[i] = 1;
        for(int j = 0; j < i; j++)
        {
            if(a[j] < a[i])
            {
                b[i] = max(b[i], b[j] + 1);
            }
        }
        x = max(x , b[i]);
    }
    cout << x << endl;
    return 0;
}