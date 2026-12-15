#include <iostream>
using namespace std;
int main()
{
    const int MAX = 5;
    int arr[MAX];
    int count = 0;
    int m = 0;
    int f = 0;
    int mitki = 0;
    cin >> m >> f;
    int temp = m;
    while (temp != 0)
    {
        arr[count] = temp % 2;
        temp = temp / 2;
        count++;
    }
    for (int i = 3; i != -1; i--)
    {
        cout << arr[i];
    }
    cout << endl;
    for (int i = 1; i < 5; i++)
    {
        if ((m >> i) & 1 == 1)
        {
            mitki++;
        }
    }
    cout << mitki << endl;
    bool flag = false;
    for (int i = 1; i < 5; i++)
    {
        if (((m >> i) & 1) && ((f >> i) & 1))
        {
            flag = true;
        }
        else
        {
            flag = false;
        }
    }
    if (flag)
    {
        cout << "YES" << endl;
    }
    else
    {
        cout << "NO";
    }
    return 0;
}