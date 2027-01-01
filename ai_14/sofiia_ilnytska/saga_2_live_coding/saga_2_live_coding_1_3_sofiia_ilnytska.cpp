#include <iostream>
#include <cstdio>
using namespace std;
void findMax(int** table, int n, int m, int& column, int& row) {
    int maxNumber = table[0][0];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (table[i][j] > maxNumber) {
                maxNumber = table[i][j];
                column = i + 1;
                row = j + 1;
            }
        }
    }
}
int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    if (n < 1 || n > 100) {
        printf("Неправильні дані!");
        return 0;
    }
    if (m < 1 || m > 100) {
        printf("Неправильні дані!");
        return 0;
    }
    int** table = new int*[n];
    for (int i = 0; i < n; i++) {
        table[i] = new int[m];
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &table[i][j]);
            if (table[i][j] < 0 || table[i][j] > 1000) {
                printf("Неправильні дані!");
                return 0;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = 0; j < m; j++) {
            sum += table[i][j];
        }
        printf("%d ", sum);
    }
    printf("\n");
    int count = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (table[i][j] == 0) {
                count++;
            }
        }
    }
    printf("%d\n", count);
    int column = 1;
    int row = 1;
    findMax(table, n, m, column, row);
    printf("%d %d\n", column, row);

    int rows_without_zeros = 0;
    for (int j = 0; j < m; j++) {
        count = 0;
        for (int i = 0; i < n; i++) {
            if (table[i][j] == 0) {
                count++;
            }
        }
        if (count == 0) {
            rows_without_zeros++;
        }
    }
    printf("%d\n", rows_without_zeros);
    return 0;
}