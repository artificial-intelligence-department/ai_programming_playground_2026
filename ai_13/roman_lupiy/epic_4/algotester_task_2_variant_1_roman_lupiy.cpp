#include <iostream>
using namespace std;

int main()
{
    int n;
    cin >> n;

    int min1 = 1000000, min2 = 1000000;    // найменше і друге найменше
    int max1 = -1, max2 = -1;              // найбільше і друге найбільше

    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;

        if (x < min1) { min2 = min1; min1 = x; }
        else if (x < min2) { min2 = x; }

        if (x > max1) { max2 = max1; max1 = x; }
        else if (x > max2) { max2 = x; }
    }

    if (n <= 2)
        cout << 0 << endl;
    else
    {
        int removeMax = max2 - min1;       // викидаємо найбільший
        int removeMin = max1 - min2;       // викидаємо найменший
        cout << (removeMax < removeMin ? removeMax : removeMin) << endl;
    }
    return 0;
}