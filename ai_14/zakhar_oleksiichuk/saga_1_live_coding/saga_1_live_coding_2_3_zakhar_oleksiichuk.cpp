#include <cstdio>

using namespace std;

void countSums(int **mt, int n, int m, int *sums)
{
    int sInd = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            sums[sInd] += mt[i][j];
            sInd++;
            if (sInd > m - 1)
                sInd = 0;
        }
    }
}

int main()
{
    int n, m;
    while (scanf("%d", &n) != 1)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    };

    while (scanf("%d", &m) != 1)
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    };

    if (n < 1 || m < 1 || n > 100 || m > 100)
    {
        printf("Invalid input\n");
        return 0;
    }

    char **names = new char *[m];
    for (int i = 0; i < m; i++)
    {
        names[i] = new char[21];
        scanf("%s", names[i]);
    }

    int **purchaces = new int *[n];
    for (int i = 0; i < n; i++)
    {
        purchaces[i] = new int[m];
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            scanf("%d", &purchaces[i][j]);
        }
    }

    int *summaries = new int[m];

    countSums(purchaces, n, m, summaries);
    int totalSum = 0;
    for (int i = 0; i < m; i++)
    {
        totalSum += summaries[i];
        printf("%d ", summaries[i]);
    }
    printf("\n");

    int maxInd = 0;
    int minInd = 0;

    for (int i = 0; i < m; i++) {
        if (summaries[i] > summaries[maxInd]) maxInd = i;
        if (summaries[i] < summaries[minInd]) minInd = i;
    }

    printf("%s\n", names[maxInd]);
    double avg = (double)totalSum / n;
    printf("%.2f\n", avg);
    printf("%s\n", names[minInd]);

    for (int i = 0; i < m; i++)
    {
        delete[] names[i];
    }
    delete[] names;

    for (int i = 0; i < m; i++)
    {
        delete[] purchaces[i];
    }
    delete[] purchaces;
    return 0;
}