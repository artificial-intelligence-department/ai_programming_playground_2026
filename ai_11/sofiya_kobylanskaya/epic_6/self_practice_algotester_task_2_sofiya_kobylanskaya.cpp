#include <iostream>
using namespace std;

struct Basket
{
    long long apples;
    long long price;
    long long minPrice;
};

int main()
{
    int n;
    cin >> n;

    Basket *baskets = new Basket[n];

    for (int i = 0; i < n; i++)
    {
        cin >> baskets[i].apples;
    }

    long long b;
    cin >> b;

    for (int i = 0; i < n; i++)
    {
        cin >> baskets[i].price;
        baskets[i].minPrice = baskets[i].price;
    }

    long long minCost = 0;

    for (int i = 0; i < n; i++)
    {
        minCost += baskets[i].apples * baskets[i].price;
    }

    for (int shift = 1; shift < n; shift++)
    {
        long long cost = b * shift;

        for (int i = 0; i < n; i++)
        {
            int next = (i + shift) % n;

            if (baskets[next].price < baskets[i].minPrice)
            {
                baskets[i].minPrice = baskets[next].price;
            }

            cost += baskets[i].apples * baskets[i].minPrice;
        }

        if (cost < minCost)
        {
            minCost = cost;
        }
    }

    cout << minCost << '\n';

    delete[] baskets;

    return 0;
}