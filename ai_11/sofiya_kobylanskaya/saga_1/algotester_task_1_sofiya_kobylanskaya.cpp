// Підрахунок голосів

#include <iostream>
using namespace std;

int main()
{
    int n, m, k;
    cin >> n >> m >> k;

    // Критерій 6: одновимірний масив для зберігання кількості бюлетенів у кожній урні.
    int a[100000];

    for (int i = 0; i < m; i++)
    {
        cin >> a[i];
    }

    int workers = 1;
    long long sum = 0;
    int i = 0;

    // Критерій 8: цикл do while для розподілу урн між членами комісії.
    do
    {
        if (sum + a[i] <= k)
        {
            sum += a[i];
            i++;

            // Критерій 11: continue для переходу до наступної урни, break для завершення циклу, якщо членів комісії недостатньо.
            continue;
        }

        workers++;

        if (workers > n)
        {
            break;
        }

        sum = 0;

    } while (i < m);

    if (workers > n)
    {
        cout << -1 << endl;
    }
    else
    {
        cout << n - workers << endl;
    }

    return 0;
}