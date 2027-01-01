#include <cstdio>
void findMinMax(int *k, int n, int &minV, int &maxV)
{
    for (int i = 0; i < n; i++)
    {
        if (k[i] < minV)
        {
            minV = k[i];
        }
        if (k[i] > maxV)
        {
            maxV = k[i];
            
        }
    }
}
int main() {
    int n;
    scanf("%d", &n);
    if (n < 1 || n > 1000)
    {
        printf("Error");
        return 1;
    }
    int *k = new int [n];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &k[i]);
    }
    for (int i = 0; i < n; i++)
    {
        if (k[i] < 1 || k[i] > 1000)
        {
            printf("Error");
            return 1;
        }
    }
    int minV = k[0];
    int maxV = k[0];
    findMinMax(k, n, minV, maxV);
    int numberMin;
    int numberMax;
    for (int i = 0; i < n; i++)
    {
        if (k[i] == minV)
        {
            numberMin = i + 1;
        }
        if (k[i] == maxV)
        {
            numberMax = i + 1;
        }
    }
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        if (k[i] == minV)
        {
            count++;
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (count > 1)
        {
            minV = k[minV];
        }
        if (k[maxV] > 1)
        {
            maxV = k[maxV - 1];
        }
    }
    printf("%d %d\n", minV, numberMin);
    printf("%d %d\n", maxV, numberMax); 
    printf("%d\n", count);
    for (int i = 0; i < n; i++)
    {
        printf("%d ", k[i]);
    }
    delete[] k;
    k = nullptr;
    return 0;
}