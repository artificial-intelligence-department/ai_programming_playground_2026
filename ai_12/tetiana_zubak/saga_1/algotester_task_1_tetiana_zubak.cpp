/*
Задача Algotester: Відновіть матрицю
Зубак Тетяна
ШІ-12
*/
#include <cstdio>

using namespace std;

int matrix[101][101]; // 7. Двовимірний масив(для збереження елементів матриці розміром n на m)

// 12. Рекурсивна функція(для заповнення порожніх клітинок матриці початковими значеннями)
void mx(int i, int j, int n, int m, int val) {
    if(i == n) return;
    if(j == m) {
        mx(i + 1, 0, n, m, val);
        return;
    }
    if(matrix[i][j] == 0) matrix[i][j] = val++;
    mx(i, j + 1, n, m, val);
}

int main(){
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);
    int max_nm = (n > m) ? n : m;
    if (k < max_nm || k > n + m - 1) {
        printf("NI\n");
        return 0;
    }
    printf("TAK\n");

    int c = n + m - k;
    int top = n * m;
    for (int i = 0; i < c; i++) matrix[i][i] = top--;
    for (int i = c; i < n; i++) matrix[i][0] = top--;
    for (int j = c; j < m; j++) matrix[0][j] = top--;
    mx(0, 0, n, m, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            printf("%d ", matrix[i][j]);
        printf("\n");
    }

    return 0;
}