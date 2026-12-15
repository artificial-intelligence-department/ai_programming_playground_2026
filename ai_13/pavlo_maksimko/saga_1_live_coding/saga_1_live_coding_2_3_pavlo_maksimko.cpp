#include <cstdio>
#include <cctype>
#include <cstring>

using namespace std;

const int MAX = 100;
const int MIN = 1;
const int CUP_MAX = 1000;
const int SYMB = 22;

bool validInt(int &value, int max, int min);
int *sumDrinks(int **count, const int &n, const int &m);
int minIndex(int *count_all, const int &m);
int maxIndex(int *count_all, const int &m);
void memoryClear(int **&count, int &n, int &m, int *&count_all);

int main()
{
    int n, m;
    if(!validInt(n, MAX, MIN))
    {
        printf("Помилка: Некоректне введення!\n");
        return 1;
    }
    if(!validInt(m, MAX, MIN))
    {
        printf("Помилка: Некоректне введення!\n");
        return 1;
    }
    char names[MAX][SYMB];

    for(int i = 0; i < m; i++)
    {
        int input = scanf("%22s", names[i]);
        if(input == 0 || input == -1)
        {
            printf("Помилка: Некоретне введення!\n");
            return 1;
        }
        if(strlen(names[i]) > 20)
        {
            printf("Помилка: Некоретне введення!\n");
            return 1;
        }
    }

    int **count = new int*[n];
    for(int i = 0; i < n; i++)
    {
        count[i] = new int[m];
    }
    
    int sum = 0;

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            if(!validInt(count[i][j], CUP_MAX, 0))
            {
                printf("Помилка: Некоректне введення!\n");
                for(int i = 0; i < n; i++)
                {
                    delete[] count[i];
                    count[i] = nullptr;
                }
                delete[] count;
                count = nullptr;
                n = 0;
                m = 0;
                return 1;
            }
            sum += count[i][j];
        }
    }
    int *count_all = sumDrinks(count, n, m);


    for(int i = 0; i < m; i++)
    {
        printf("%d ", count_all[i]);
    }
    printf("\n");

    int min_index = minIndex(count_all, m);
    int max_index = maxIndex(count_all, m);

    printf("%s\n", names[max_index]);
    printf("%.2lf\n", (double)sum / n);
    printf("%s\n", names[min_index]); 

    memoryClear(count, n, m, count_all);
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

int *sumDrinks(int **count, const int &n, const int &m)
{
    int *count_all = new int[m];
    for(int i = 0; i < m; i++)
    {
        count_all[i] = 0;
    }

    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            count_all[i] += count[j][i];
        }
    }
    return count_all;
}

int minIndex(int *count_all, const int &m)
{
    int min_index = 0;
    for(int i = 0; i < m; i++)
    {
        if(count_all[i] <= count_all[min_index]) min_index = i;
    }
    return min_index;
}

int maxIndex(int *count_all, const int &m)
{
    int max_index = 0;
    for(int i = 0; i < m; i++)
    {
        if(count_all[i] > count_all[max_index]) max_index = i;
    }
    return max_index;
}

void memoryClear(int **&count, int &n, int &m, int *&count_all)
{
    delete[] count_all;
    count_all = nullptr;
    for(int i = 0; i < n; i++)
    {
        delete[] count[i];
        count[i] = nullptr;
    }
    delete[] count;
    count = nullptr;
    n = 0;
    m = 0;
    return;
}