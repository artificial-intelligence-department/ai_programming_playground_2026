#include <iostream>
using namespace std;

int a[100001];
int main()
{
    int n;
    // Критерій 8: в коді використаний do while цикл
    do
    {
        cin >> n;
    } while (n < 1);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    int mn = a[0];
    int mx = a[0];

    for (int i = 0; i < n; i++)
    {
        if (a[i] < mn)
        {
            mn = a[i];
        }
        if (a[i] > mx)
        {
            mx = a[i];
        }
    }

    cout << mx - mn << endl;

    return 0;
}