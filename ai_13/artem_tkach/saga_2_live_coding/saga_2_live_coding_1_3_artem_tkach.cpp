#include <cstdio> 

void returnLargest(int** arr,int n, int m, int& maxShelf, int& maxPlace) {
    int maxNum = 0;
    for (int i = 0; i<n;i++) {
        for (int j = 0;j<m;j++) {
            if (arr[i][j] > maxNum) {maxNum = arr[i][j]; maxShelf = i; maxPlace = j;}
        }
    }
}

int main() {
    int m, n;
    int maxShelf = 1, maxPlace = 1;
    int sum = 0, emptyCount = 0;
    scanf("%d %d", &m, &n);

    int** storage = new int*[n];
    for (int i = 0; i < n; i++) {
        storage[i] = new int[m];
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &storage[i][j]);
            sum += storage[i][j];
            if (storage[i][j] == 0) emptyCount++;
        }
        printf("%d ", sum);                         // баг, щось не так із сумою
        sum = 0;
    }
    printf("\n%d\n", emptyCount);

    returnLargest(storage, n, m, maxShelf, maxPlace);

    printf("%d %d\n", maxShelf, maxPlace);


    for(int i = 0; i < n; i++) {
        delete[] storage[i];
    }
    delete[] storage;

    return 0;
}