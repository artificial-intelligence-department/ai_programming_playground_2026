// Яблука
#include <iostream>

struct Basket
{
    long long q;
    long long p;
};

int main()
{
    int n;
    std::cin >> n;

    Basket *shop = new Basket[n];

    for (int i = 0; i < n; i++)
        std::cin >> shop[i].q;

    long long b;
    std::cin >> b;

    for (int i = 0; i < n; i++)
        std::cin >> shop[i].p;

    int *minPrice = new int[n];

    for (int i = 0; i < n; i++)
        minPrice[i] = shop[i].p;

    long long answer = 10000000000000000;

    for (int k = 0; k < n; k++)
    {
        long long sum = k * b;

        for (int i = 0; i < n; i++)
        {
            if (shop[(i + k) % n].p < minPrice[i])
                minPrice[i] = shop[(i + k) % n].p;

            sum += shop[i].q * minPrice[i];
        }

        if (sum < answer)
            answer = sum;
    }

    std::cout << answer << '\n';

    delete[] minPrice;
    delete[] shop;

    return 0;
}