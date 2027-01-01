#include <iostream>
using namespace std;
int sum(int b[], int n)
{
    if (n == 0)
    {
        return 0;
    }
    return b[n - 1] + sum(b, n - 1);
}
int main() {
    int n, X;
    cin >> n >> X;
    int b[n];
    for (int i = 0; i < n; i++)
    {
        cin >> b[i];
    }
    int count = 0;
    int number;
    for (int i = 0; i < n; i++)
    {
        if (b[i] >= X)
        {
            count++;
        }
        if (b[i] == X)
        {
            number = i + 1;
        }
    } 
    int arraysum = sum(b, n);
    cout << count << endl;
    for (int i = 0; i < n; i++)
    {
        if (b[i] == X)
        {
            cout << number << endl;
        }
        else
        {
            cout << 0 << endl;
        }
    }
    cout << arraysum << endl;
    return 0;
}