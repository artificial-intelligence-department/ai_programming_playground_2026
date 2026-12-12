#include <iostream>
using namespace std;

// [Критерій 12] Рекурсивна функція: алгоритм Евкліда НСД(a, b) = НСД(b, a mod b), рекурсія завершується, коли b == 0
long long gcd(long long a, long long b)
{
    if (b == 0)
    {
        return a;
    }
    return gcd(b, a % b);
}

int main()
{
    long long a;
    long long b;
    cin >> a;
    cin >> b;

    long long g = gcd(a, b);
    long long nums[2] = {a / g, b / g};
    long long product = nums[0] * nums[1];

    long long parts[64];
    int count = 0;

    for (int t = 0; t < 2; t++)
    {
        long long v = nums[t];
        for (long long d = 2; d * d <= v; d++)
        {
            if (v % d == 0)
            {
                long long power = 1;
                while (v % d == 0)
                {
                    v /= d;
                    power *= d;
                }
                parts[count] = power;
                count++;
            }
        }
        if (v > 1)
        {
            parts[count] = v;
            count++;
        }
    }

    long long best = 1;
    for (long long mask = 0; mask < (1LL << count); mask++)
    {
        long long p = 1;
        for (int i = 0; i < count; i++)
        {
            if (mask & (1LL << i))
            {
                p *= parts[i];
            }
        }
        if (p <= product / p && p > best)
        {
            best = p;
        }
    }

    cout << g * best << " " << g * (product / best);
}