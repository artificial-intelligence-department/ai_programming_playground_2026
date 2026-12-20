/*
    Марічка і печиво 0011
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>

using namespace std;

int main()
{
    int n;
    cin >> n;

    long long* arr = new long long[n];
    for(long long* p = arr; p < arr + n; p++)
    {
        cin >>*p;
    }

    long long total = 0;
    for(long long* p = arr; p < arr + n; p++)
    {
        total += (*p-1);
    }
    cout << total << endl;

    delete[] arr;

    return 0;
}