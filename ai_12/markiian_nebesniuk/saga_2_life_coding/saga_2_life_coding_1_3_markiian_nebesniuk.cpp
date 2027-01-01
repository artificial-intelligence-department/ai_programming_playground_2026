#include <cstdio>



int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    if (n < 1 || n > 100 || m < 1 || m > 100) return 1;

    int** a = new int*[n];
    for (int i = 0; i < n; i++) {
        a[i] = new int[m];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &a[i][j]);
            if (a[i][j] < 0 || a[i][j] > 1000) {   
                for (int k = 0; k < n; k++) {
                    delete[] a[k];
                }
                delete[] a;
                a = nullptr;
                return 1;
            }
        }
    }


    int count = 0;

    for (int i = 0; i < n; i++) {
        int rowSum = 0;
        for (int j = 0; j < m; j++) {
            rowSum += a[i][j];
            if (a[i][j] == 0) {
                count++;
            }
        }
        if (i > 0) {
            printf(" ");
        }
        printf("%d", rowSum);
    }
    printf("\n");

    printf("%d\n", count);

    int maxRow, maxCol;

}