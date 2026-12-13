// Algotester: Депутатські краватки
#include <iostream>
#include <iomanip>
using namespace std;

long long countTies(long long *a, int n, double len)
{
    long long cnt = 0;
    for (int i = 0; i < n; i++)
        cnt += (long long)(a[i] / len);
    return cnt;
}

int main()
{
    int n, m;
    cin >> n >> m;

    long long *a = new long long[n]; 
    long long mx = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        if (a[i] > mx)
            mx = a[i];
    }

    double left = 0, right = mx;
    for (int it = 0; it < 100; it++)
    {
        double mid = (left + right) / 2;
        if (countTies(a, n, mid) >= m)
            left = mid;  
        else
            right = mid; 
    }

    cout << fixed << setprecision(6) << left << endl;

    delete[] a;
    return 0;
}