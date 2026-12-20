/*
    lab 2 v3
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>

using namespace std;

int main()
{
    int N , a[1001];
    cin >> N;
    for(int i = 1; i <= N; i++)
    {
        cin >> a[i];
    }
    int d1 = 1;
    int d2 = N;

    while(true)
    {
        if(d1 == d2)
        {
            cout << d1 << " " << d2 << endl;
            cout << "Collision" << endl;
            break;
        }
        if(d1 > d2)
        {
            cout << d1 << " " << d2 << endl;
            cout << "Miss" << endl;
            break;
        }
        if(d1 + 1 == d2)
        {
            cout << d1 << " " << d2 << endl;
            cout << "Stopped" << endl;
            break;
        }
        d1 += a[d1];
        d2 -= a[d2];
    }

    return 0;
}