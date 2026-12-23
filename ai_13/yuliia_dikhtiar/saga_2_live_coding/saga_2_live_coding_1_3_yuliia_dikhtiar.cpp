#include <cstdio>

void find_max (int** matrix, int n, int m, int& max_row, int& max_col) {
    int max_val = matrix[0][0];
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (matrix[i][j] > max_val) {
                max_val = matrix[i][j];
                max_row = i + 1;
                max_col = j + 1;
            }
        }
    }
}

int main () {
    int n = 0;
    int m = 0;

    if (scanf("%d %d", &n, &m) != 2) {
        return 1;
    }

    if (n < 1 || n > 100 || m < 1 || m > 100) {
        return 1;
    }

    int** matrix = new int*[n];
    for (int i = 0; i < n; i++) {
        matrix[i] = new int[m];
        for (int j = 0; j < m; j++) {
            if (scanf("%d", &matrix[i][j])!= 1) {
                for (int k = 0; k <= i; k++) {
                    delete[] matrix[k];
                }
                delete[] matrix;
                return 1;
            }

            if (matrix[i][j] < 0 || matrix[i][j] > 1000) {
                for (int k = 0; k <= i; k++) {
                    delete[] matrix[k];
                }
                delete[] matrix;
                return 1;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        int row_sum = 0;
        for (int j = 0; j < m; j++) {
            row_sum += matrix[i][j];
        }
        printf("%d%s", row_sum, (i == n - 1) ? "" : " ");
    }
    printf("\n");

    int empty = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (matrix[i][j] == 0) {
                empty++;
            }
        }
    }
    printf("%d\n", empty);

    int max_row = 1;
    int max_col = 1;
    find_max(matrix, n, m, max_row, max_col);
    printf("%d %d\n", max_row, max_col);

    int full_cols = 0;
    for (int j = 0; j < m; j++) {
        bool has_zero = false;
        for (int i = 0; i < n; i++) {
            if (matrix[i][j] == 0) {
                has_zero = true;
                break;
            }
        }
        if (!has_zero) {
            full_cols++;
        }
    }

    printf("%d\n", full_cols);

    for (int i = 0; i < n; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;

    return 0;
}