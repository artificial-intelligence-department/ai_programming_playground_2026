#include <cstdio>
using namespace std;
const int MIN_SIZE = 1;
const int MAX_SIZE = 100;
const int MAX_ARR_SIZE = 1000;
const int MIN_ARR_SIZE = 0;
void findMax(int& best_index_j, int& best_index_i, int** arr, int n, int m)
{
    int max = arr[0][0];
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if(arr[i][j] > max){
                max = arr[i][j];
                best_index_i = i;
                best_index_j = j;
            }
        }     
    }
}
int main()
{
    int n,m;
    scanf("%d%d", &n, & m);
    if(n < MIN_SIZE || m < MIN_SIZE){
        printf("Введено невалідні дані.\n");
        return 1;
    }
    else if(n > MAX_SIZE || m > MAX_SIZE){
        printf("Введено невалідні дані.\n");
        return 1;
    }
    int** matrix = new int*[n];
    for (int i = 0; i < n; i++)
    {
        matrix[i] = new int[m];
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            scanf("%d", &matrix[i][j]);
            if(matrix[i][j] > MAX_ARR_SIZE || matrix[i][j] < MIN_ARR_SIZE){
                printf("Введено невалідні дані.Вихід з програми.\n");
                return 1;
            }
        }
    }
    int sum = 0;
    int void_count = 0;
    for (int i = 0; i < n; i++)
    {
        int sum = 0;
        for (int j = 0; j < m; j++)
        {
            if(matrix[i][j] == 0){
                void_count++;
            }
            sum += matrix[i][j];
        }
        printf("%d ", sum);
    }
    int best_i = 0;
    int best_j = 0;
    printf("\n%d\n", void_count);
    findMax(best_i, best_j, matrix, n, m);
    best_i++;
    best_j++;
    printf("%d %d\n", best_i, best_j);
    int countWithoutZeroes = 0;
    for(int j = 0;j < m;j++){
        bool hasZeroesInCol = false;
        for(int i = 0;i < n;i++){
            if(matrix[i][j] == 0){
                hasZeroesInCol = true;
                break;
            }
        }
        if(!hasZeroesInCol){
            countWithoutZeroes++;
        }
    }
    printf("%d\n", countWithoutZeroes);
    for (int i = 0; i < n; i++)
    {
        delete[] matrix[i];
    }
    delete[] matrix;
}