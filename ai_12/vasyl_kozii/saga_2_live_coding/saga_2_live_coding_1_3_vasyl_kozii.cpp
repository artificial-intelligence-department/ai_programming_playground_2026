#include <iostream>
#include <cstdio>
using namespace std;
void MAX(int** x, int n, int m, int &MaxN, int &MaxM)
{
    int max=0;
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            if(x[i][j]>max)
            {
                max=x[i][j];
                MaxN=i+1;
                MaxM=j+1;
            }
        }
    }
}
int main()
{
    int n, m;
    if(!(scanf("%d", &n)) || n<1 || n>100)
    {
        printf("Неправильний ввід, вибачте");
        return 0;
    }
    if(!(scanf("%d", &m)) || m<1 || m>100)
    {
        printf("Неправильний ввід, вибачте");
        return 0;
    }
    int**x = new int*[n];
    for(int i=0; i<n; i++)
    {
        x[i] = new int[m];
    }
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<m; j++)
        {
            int a;
            if(!(scanf("%d", &a)) || a<0 || a>1000)
            {
                printf("Неправильний ввід, вибачте");
                return 0;
            }
            x[i][j]=a;
        }
    }
    int ans2=0;
    for(int i=0; i<n; i++)
    {
        int sum=0;
        for(int j=0; j<m; j++)
        {
            sum+=x[i][j];
            if(x[i][j]==0)
            {
                ans2++;
            }
        }
        printf("%d ", sum);
    }
    printf("\n");
    printf("%d\n", ans2);
    int MaxN=1;
    int MaxM=1;
    MAX(x, n, m, MaxN, MaxM);
    printf("%d", MaxN);
    printf(" ");
    printf("%d\n", MaxM);
    int ans4=0;
    for(int j=0; j<m; j++)
    {
        bool y=true;
        for(int i=0; i<n; i++)
        {
            if(x[i][j]==0)
            {
                y=false;
            }
        }
        if(y)
        {
            ans4++;
        }
    }
    printf("%d", ans4);
    for(int i=0; i<n; i++)
    {
        delete[] x[i];
    }
    delete[] x;
}