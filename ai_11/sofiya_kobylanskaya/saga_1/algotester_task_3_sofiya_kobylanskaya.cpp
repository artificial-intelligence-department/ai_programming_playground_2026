// Дивна підматриця

#include <iostream>
using namespace std;

// Критерій 7: двовимірний масив для зберігання префіксних сум матриці.
int a[2001][2001];

int main()
{
    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            int x;
            cin >> x;

            a[i][j] = (x % 2 + a[i - 1][j] + a[i][j - 1] + a[i - 1][j - 1]) % 2;
        }
    }

    int maxArea = 0;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            if (a[i][j] == 1)
            {
                int area = i * j;

                if (area > maxArea)
                    maxArea = area;
            }

            if ((a[i][m] + a[i][j - 1]) % 2 == 1)
            {
                int area = i * (m - j + 1);

                if (area > maxArea)
                    maxArea = area;
            }

            if ((a[n][j] + a[i - 1][j]) % 2 == 1)
            {
                int area = (n - i + 1) * j;

                if (area > maxArea)
                    maxArea = area;
            }

            if ((a[n][m] + a[i - 1][m] + a[n][j - 1] + a[i - 1][j - 1]) % 2 == 1)
            {
                int area = (n - i + 1) * (m - j + 1);

                if (area > maxArea)
                    maxArea = area;
            }
        }
    }

    cout << maxArea << endl;

    return 0;
}