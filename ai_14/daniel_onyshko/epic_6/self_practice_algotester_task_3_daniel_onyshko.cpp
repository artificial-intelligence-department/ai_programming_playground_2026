// Algotester: Подарунки
#include <iostream>
using namespace std;

const long long MOD = 1000000007;
const int N = 2005;

long long dp[N + 1];   // dp[m] - скільки процесів дають m подарунків у коробці 1
long long newDp[N + 1];

int main()
{
    long long n;
    int k;
    cin >> n >> k;

    dp[1] = 1;

    for (int step = 0; step < k; step++)
    {
        for (int m = 0; m <= n; m++)
            newDp[m] = 0;

        for (long long m = 0; m <= n; m++)
        {
            if (dp[m] == 0)
                continue;
            long long down = m * (n - 1) % MOD; // з коробки 1 в іншу
            long long up = n - m;               // з іншої в коробку 1
            long long stay = ((n * n - down - up) % MOD + MOD) % MOD;

            newDp[m] = (newDp[m] + dp[m] * stay) % MOD;
            if (m > 0)
                newDp[m - 1] = (newDp[m - 1] + dp[m] * down) % MOD;
            if (m < n)
                newDp[m + 1] = (newDp[m + 1] + dp[m] * up) % MOD;
        }

        for (int m = 0; m <= n; m++)
            dp[m] = newDp[m];
    }

    long long total = 1; // n^(2k)
    for (int i = 0; i < 2 * k; i++)
        total = total * n % MOD;

    long long nonEmpty = ((total - dp[0]) % MOD + MOD) % MOD;
    cout << n * nonEmpty % MOD << "\n";
    return 0;
}