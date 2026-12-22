/*
  	lab 4 v2(з STL)
  	Соколовський Дмитро
  	ШІ-12
*/
#include <cstdio>
#include <algorithm>

using namespace std;

int main()
{
    int n , k;
    scanf("%d %d", &n, &k);
    int a[1000];
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    sort(a , a + n);
    n = unique(a , a + n) - a;
    k = k % n;
    rotate(a , a + k, a + n);

    printf("%d\n", n);
    for(int i = 0; i < n; i++)
    {
        printf("%d ", a[i]);
    }
    printf("\n");

    return 0;
}