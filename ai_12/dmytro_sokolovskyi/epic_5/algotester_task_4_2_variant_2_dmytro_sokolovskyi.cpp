/*
  	lab 4 v2(без STL)
  	Соколовський Дмитро
  	ШІ-12
*/
#include <cstdio>

using namespace std;

void sort(int a[] , int n)
{
    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(a[j] > a[j + 1])
            {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
        }
    }
}

int unique(int a[] , int n)
{
    int m = 1;
    for(int i = 1; i < n; i++)
    {
        if(a[i] != a[m - 1])
        {
            a[m] = a[i];
            m++;
        }
    }
    return m;
}

void rotate(int a[] , int n , int k)
{
    int x[1000];
    for(int i = 0; i < n; i++)
    {
        x[i] = a[(i + k) % n];
    }
    for(int i = 0; i < n; i++)
    {
        a[i] = x[i];
    }
}

int main()
{
    int n, k;
    scanf("%d %d", &n, &k);

    int a[1000];
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    sort(a , n);
    n = unique(a , n);
    rotate(a , n , k);

    printf("%d\n", n);
    for(int i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }
    printf("\n");

    return 0;
}