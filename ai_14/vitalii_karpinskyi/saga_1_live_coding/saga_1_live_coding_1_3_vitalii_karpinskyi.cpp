#include <cstdio>
#include <iostream>

using namespace std;

int main() {
    int n, m;
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        return 0;
    }

    if (scanf("%d", &m) != 1 || m < 1 || m > 100) {
        return 0;
    }
    char c = getchar();
    char **storage = new char*[n];
    for (int i = 0; i < n; i++) {
        storage[i] = new char[m];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if ((scanf("%c", storage[i]))|| storage[i][j] != 'x' || storage[i][j] != '.') {
                return 0;
            }
        }
        c = getchar();
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%c", storage[i][j]);
        }
        printf("\n");
    }
    
    printf("\n");





    for (int i = 0; i < n; i++) {
        delete[] storage[i];
    }
    delete[] storage;
    return 0;
}