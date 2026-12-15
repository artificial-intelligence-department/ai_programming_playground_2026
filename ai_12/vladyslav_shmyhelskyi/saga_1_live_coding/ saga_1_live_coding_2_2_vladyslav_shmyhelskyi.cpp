// Задача 2. Акція на каву
#include <iostream>
using namespace std;

void findmin(int x, int y, int z, int &min)
{
    if (x < min)
    {
        min = x;
    }
    if (y < min)
    {
        min = y;
    }
    else if (z < min)
    {
        min = z;
    }
}
int main()
{
    int n;
    cin >> n;
    if (n < 1 || n > 5000)
    {
        return 0;
    }
    int p[5005];
    int discount = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> p[i];
        if (p[i] < 1 || p[i] > 1000000)
        {
            return 0;
        }
    }

    p[n + 1] = -1000;
    p[n + 2] = -1000;
    p[n + 3] = -1000;
    int total = 0;
    for (int i = 0; i < n; i++)
    {
        total += p[i];
    }

    for (int i = 0; i < n; i += 3)
    {

        if (i != -1000 && i + 1 != -1000 && i + 2 != -1000)
        {
            int min = p[i];
            findmin(p[i], p[i + 1], p[i + 2], min);
            if (min <= 10000)
            {
                total = total - min;
                discount += min;
            }
            if (min > 10000)
            {
                total -= (min - 10000);
                discount += 10000;
            }
        }
    }

    cout << total << endl;
    cout << discount;

    return 0;
}