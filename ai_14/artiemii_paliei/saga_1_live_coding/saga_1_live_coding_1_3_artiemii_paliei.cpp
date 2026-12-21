#include <stdio.h>
#include <cstring>

void func(char *row, int m, int &free, int &max)
{
    int cur_max = 1;
    for (int i = 0; i < m; i++)
    {
        if (row[i] == '.')
            free++;
    }
    for (int i = 0; i < m; i++)
    {
        cur_max = 1;
        int j = i;
        while (j + 1 < m)
        {
            if ((row[j] == '.') && (row[j + 1] == '.'))
                cur_max++;
            else
                break;
            j++;
        }
        if (cur_max > max)
        {
            max = cur_max;
        }
    }
    if (free == 0)
        cur_max = 0;
}

int main()
{
    int n, m, count = 0;

    scanf("%i %i", &n, &m);

    if (n < 1 || n > 100 || m < 1 || m > 100)
    {
        printf("Input is invalid. Numbers must be in range from 1 to 100\n");
        return 1;
    }

    char **tdarr = new char *[n];
    for (int i = 0; i < n; i++)
        tdarr[i] = new char[m + 1];

    for (int i = 0; i < n; i++)
    {
        scanf("%s", tdarr[i]);
        for (int j = 0; j < m; j++)
        {
            if (tdarr[i][j] != '.' && tdarr[i][j] != 'X')
            {
                printf("Input is invalid. Row have to has '.' or 'X'\n");
                return 1;
            }
        }
    }

    int max_index = 0, overall_max = 1;
    for (int i = 0; i < n; i++)
    {
        int free = 0, cur_max = 1;
        func(tdarr[i], m, free, cur_max);
        if (cur_max > overall_max)
        {
            max_index = i;
            overall_max = cur_max;
            if (free == 0)
                max_index = 0;
        }
        if (free == 0)
            cur_max = 0;
        printf("%d %d\n", free, cur_max);
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            if (tdarr[i][j] == 'X')
                count++;
    }

    printf("%.2lf\n%d\n", ((double(count) * 100) / (n * m)), max_index + 1);

    //Лише доробити вивід індекса

    for (int i = 0; i < n; i++)
        delete[] tdarr[i];

    delete[] tdarr;

    return 0;
}