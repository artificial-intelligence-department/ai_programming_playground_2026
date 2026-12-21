#include <cstdio>
#include <cstring>

int* countSums (int** a, int n, int m)
{
    int *sum = new int[m];
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            sum[j] += a[i][j];
        }
    }
    return sum;
}

int main()
{
    int n = 0;
    int m = 0;
    int sum = 0;
    double avg = 0;

    scanf("%d %d", &n, &m);
    if (n < 0 || n > 100 || m < 0 || m > 100)
    {
        printf("Wrong input\n");
        return 1;
    }

    int **bought = new int*[n];
    for (int i = 0; i < n; i++)
    {
        bought[i] = new int[m];
    }

    char **words = new char*[m];
    for (int i = 0; i < m; i++)
    {
        char word[21] = {'\0'};
        scanf("%s", word);
        if (strlen(word) > 20)
        {
            printf("Wrong input\n");
            return 1;
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            scanf("%d", &bought[i][j]);
        }
    }

    for (int i = 0; i < m; i++)
    {
        printf("%s ", words[i]);
    }
    printf("\n");

    int *sums = countSums(bought, n, m);

    for (int i = 0; i < m; i++)
    {
        printf("%d ", sums[i]);
        sum += sums[i];
    }
    printf("\n");

    //пройти по масиву sums, зберегти індекс найбільшої та найменшої
    //вивести назву за найбільшим індексом 

    avg = sum/(n*m);
    printf("%.2f", avg);

    //вивести назву за найбменшим індексом 

    for (int i = 0; i < n; i++)
    {
        delete[] bought[i];
    }
    delete[] bought;
    bought = nullptr;
    for (int i = 0; i < n; i++)
    {
        delete[] words[i];
    }
    delete[] words;
    words = nullptr;

    return 0;
}