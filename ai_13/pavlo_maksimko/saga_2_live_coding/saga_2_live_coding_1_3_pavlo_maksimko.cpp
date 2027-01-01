#include <cstdio>

using namespace std;

const int MAX = 100;
const int MIN = 0;
const int MAX_MED = 1000;

bool validInt(int &value, int max, int min);
void sumRows(int **med, int n, int m);
void maxMed(int **med, int n, int m, int &max_n, int &max_m);
void countTypes(int **med, int n, int m);
void clearMemory(int **&med, int &n);

int main()
{
    int n, m;
    if(!validInt(n, MAX, MIN) || !validInt(m, MAX, MIN))
    {
        printf("Некоректно введені дані!\n");
        return 1;
    }

    int **med = new int*[n];
    for(int i = 0; i < n; i++)
    {
        med[i] = new int[m];
    }

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            if(!validInt(med[i][j], MAX_MED, MIN))
            {
                printf("Некоректно введені дані!\n");
                clearMemory(med, n);
                return 1;
            }
        }
    }

    sumRows(med, n, m);
    
    int max_n, max_m;
    maxMed(med, n, m, max_n, max_m);
    printf("%d %d\n", max_n + 1, max_m + 1);
    countTypes(med, n, m);

    return 0;
}

bool validInt(int &value, int max, int min)
{
    long long m;
    int input = scanf("%lld", &m);
    if(input == 0 || input == -1) return false;
    if(m < min || m > max) return false;
    value = (int)m;
    return true;
}

void sumRows(int **med, int n, int m)
{
    int count = 0;
    for(int i = 0; i < n; i++)
    {
        int sum = 0;
        for(int j = 0; j < m; j++)
        {
            sum += med[i][j];
            if(med[i][j] == 0) count++;
        }
        printf("%d ", sum);
    }
    printf("\n%d\n", count);
    return;
}

void maxMed(int **med, int n, int m, int &max_n, int &max_m)
{
    max_n = 0; max_m = 0;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            if(med[i][j] > med[max_n][max_m])
            {
                max_n = i;
                max_m = j;
            }
        }
    }
    return;
}

void countTypes(int **med, int n, int m)
{
    int count = 0;
    for(int j = 0; j < m; j++)
    {
        bool zero = false;
        for(int i = 0; i < n; i++)
        {
            if(med[i][j] == 0) 
            {
                zero = true;
                break;
            }
        }
        if(!zero) count++;
    }
    printf("%d\n", count);
    return;
}

void clearMemory(int **&med, int &n)
{
    for(int i = 0; i < n; i++)
    {
        delete[] med[i];
        med[i] = nullptr;
    }
    delete[] med;
    med = nullptr;
    n = 0;
}