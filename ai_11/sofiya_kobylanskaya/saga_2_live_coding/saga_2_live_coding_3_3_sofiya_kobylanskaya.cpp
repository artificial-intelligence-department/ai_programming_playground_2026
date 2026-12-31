#include <iostream>
#include <cstdio>
using namespace std;

void findMinMax(int n, int *array, int &Min)
{
    int Max = -1;
    int indexMax = -1;
    int indexMin = -1;
    for (int i = 0; i < n; i++)
    {
        if (array[i] >= Max)
        {
            Max = array[i];
            indexMax = i + 1;
        }
        if (array[i] <= Min)
        {
            Min = array[i];
            indexMin = i + 1;
        }
    }

    printf("%d %d\n", Min, indexMin);
    printf("%d %d\n", Max, indexMax);
}

int main()
{
    int n;
    if (!(scanf("%d", &n)) || n < 1 || n > 1000)
    {
        return 1;
    }
    int *array = new int[n];
    for (int i = 0; i < n; i++)
    {
        if (!(scanf("%d", &array[i])) || array[i] < 1 || array[i] > 1000)
        {
            return 1;
        }
    }

    int Min = 1001;
    findMinMax(n, array, Min);
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        if (array[i] == Min)
        {
            count++;
        }
    }
    printf("%d\n", count);

    delete[] array;
    return 0;
}