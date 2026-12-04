/*
    Лабораторна робота Алготестер. Завдання 5. Варіант 3.
    Гончаренко Семен
    ШІ-11
*/
#include <cstdio>
#include <cstdlib>

int main() {
    int N, M;
    int x, y;
    scanf("%d %d", &N, &M);
    scanf("%d %d", &x, &y);

    int farRows = x - 1;
    if (N - x > farRows) {
        farRows = N - x;
    }

    int farCols = y - 1;
    if (M - y > farCols) {
        farCols = M - y;
    }

    int highest = farRows + farCols;

    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= M; j++) {
            int dist = abs(i - x) + abs(j - y);
            int height = highest - dist;
            if (j > 1) {
                printf(" ");
            }
            printf("%d", height);
        }
        printf("\n");
    }
    return 0;
}