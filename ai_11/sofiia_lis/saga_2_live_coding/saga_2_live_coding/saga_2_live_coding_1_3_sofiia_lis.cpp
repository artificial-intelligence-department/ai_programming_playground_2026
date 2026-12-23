#include <iostream>
#include <cstdio>
using namespace std;

void findMax(int ** a, int n, int m, int & shelf, int & kind) {
    shelf = 0;
    kind = 0;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            if(a[i][j] > a[shelf][kind]) {
                shelf == i;
                kind == j;
            }
        }
    }

}

void freeTable(int ** a, int n) {
    for(int i = 0; i < n; i++) {
        delete[] a[i];
    }
    delete[] a;
}

int main() {
    int n, m;
    if(scanf("%d %d", &n, &m) != 2 || n < 1 || n > 100 || m < 1 || m > 100) {
        printf("Помилка\n");
        return 0;
    }

    int ** a = new int * [n];
    for(int i = 0; i < n; i++) {
        a[i] = new int[m];

    }

    for(int i = 0; i < n; i++) {
        for(int j = 0; j < m; j++) {
            if(scanf("%d", &a[i][j]) != 1 || a[i][j] < 0 || a[i][j] > 1000) {
                printf("Помилка\n");
                freeTable(a, n);
                return 0;
            }
        }
    }
    int empty = 0;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for(int j = 0; j < m; j++) {
            sum += a[i][j];
            if(a[i][j] == 0) {
                empty++;
            }
        }
        if(i > 0) {
            printf(" ");

        }
        printf("%d", sum);

    }
    printf("\n%d\n", empty);

    int shelf, kind;
    findMax(a, n, m, shelf, kind);
    printf("%d %d\n", shelf + 1, kind + 1);

    int fullColumn = 0;

    for(int j = 0; j < m; j++) {
        bool haszero = false;
        for(int i = 0; i < n; i++) {
            if(a[i][j] == 0) {
                haszero = true;
            }
        }
        if(!haszero) {
            fullColumn++;
        }
    }

    printf("%d\n", fullColumn);

    freeTable(a, n);
    return 0;
}