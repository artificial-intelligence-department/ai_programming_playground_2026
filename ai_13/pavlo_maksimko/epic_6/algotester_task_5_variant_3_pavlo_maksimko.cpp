/*Алготестер Lab 5 варіант 3 - "Карта гори" 
Максімко Павло - СШІ-13*/

#include <iostream>

using namespace std;

struct Point {
    int x;
    int y;
};

istream &operator>>(istream &is, Point &a)
{
    return is >> a.x >> a.y;
}

int myAbs(int a);
int myMax(int a, int b);

int main()
{
    int n, m;
    cin >> n >> m;
    Point peak;
    cin >> peak;

    int max_dist = myMax(peak.x - 1, n - peak.x) + myMax(peak.y - 1, m - peak.y);

    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            int dist = myAbs(i - peak.x) + myAbs(j - peak.y);
            cout << max_dist - dist;
            if(j < m) cout << " ";
        }
        cout << endl;
    }

    return 0;
}

int myAbs(int a)
{
    if(a < 0) return -a;
    return a;
}

int myMax(int a, int b)
{
    if(a > b) return a;
    return b;
}