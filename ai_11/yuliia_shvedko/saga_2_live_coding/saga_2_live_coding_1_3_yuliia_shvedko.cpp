#include <iostream>
using namespace std;

void max_i (int **arr, int n, int m, int &a, int &b) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (arr[i][j] > arr[a][b]) {
                a = i;
                b = j;
            }
        }
    }
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2 || n < 1 || n > 100 || m < 1 || m > 100) {
        printf("Incorrect input.\n");
        return 0;
    }
    int **arr = new int *[n];
    for (int i = 0; i < n; i++) {
        arr[i] = new int[m];
        for (int j = 0; j < m; j++) {
            if (scanf("%d", &arr[i][j]) != 1 || arr[i][j] < 0 || arr[i][j] > 1000) {
                printf("Incorrect input.\n");
                for (int k = 0; k <= i; k++) {
                    delete[] arr[k];
                }
                delete[] arr;
                return 0;
            }
        }
    }
    int zero = 0;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = 0; j < m; j++) {
            sum += arr[i][j];
            if (arr[i][j] == 0) zero++;
        }
        printf("%d ", sum);
    }
    printf("\n%d\n", zero);
    int a = 0;
    int b = 0;
    max_i (arr, n, m, a, b);
    printf("%d %d\n", a + 1, b + 1);
    int w = 0;
    for (int i = 0; i < m; i++) {
        bool q = true;
        for (int j = 0; j < n; j++) {
            if (arr[j][i] == 0) q = false;
        }
        if (q) w++;
    }
    printf("%d\n", w);
    for (int i = 0; i < n; i++) {
        delete[] arr[i];
    }
    delete[] arr;
}