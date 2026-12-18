#include <cstdio>
#include <string.h>

int main() {
    int n, m;

    scanf("%d %d", &n, &m);
    int total[m];
    char** names = new char*[m];
    for (int i = 0; i < m; i++) {
        names[i] = new char[21];
        scanf("%s", names[i]);
        total[i] = 0;
    }

    int** p = new int*[n];
    for (int i = 0; i < n; i++) {
        p[i] = new int[m];
        for (int j = 0; j < m; j++) {
            scanf("%d", &p[i][j]);
        }
    }

    for (int i = 0; i < m; i++) {       // Сума по днях така ж, але i і j в іншому порядку
        for(int j = 0; j<n;j++) {
            total[i] += p[j][i];
        }
        printf("%d ", total[i]);
    }
    printf("\n");

    int min = 0;
    for (int i = 1; i < m; i++) {
        if (total[i] < total[min]) min = i;
    }
    printf("%s %d\n", names[min], total[min]);

    for (int i = 0; i < n; i++) {
        delete[] p[i];
    }
    delete[] p;

    for (int i = 0; i < m; i++) {
        delete[] names[i];
    }
    delete[] names;

    return 0;
}
