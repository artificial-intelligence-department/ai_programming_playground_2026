#include <cstdio>

void Cheapest (int a[], int& n, int& min, int cheapest[], const int max_cheap, int& count) {
    for (int i = 0; i < n; i+=3) {
    min = a[0 + i];
        for (int j = 0; j < 3; j++) {
            if(a[i + j] < min) min = a[i + j]; 
            cheapest[i] = min;
        }
        count++;
    }
}

int main() {
    int n = 0;
    int a[5000];
    char extra;
    char input[6];
    int result = scanf("%4[0-9]%c", input, &extra);
    if (result < 1 || result == 2 && extra != '\n') return 1;
    sscanf(input, "%d", &n);
    if (n < 1 || n > 5000) return 1;

    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        if (a[i] < 1 || a[i] > 1000000) return 1;
    }

    const int max_cheap = 2000;
    int cheapest[max_cheap];
    int min = 0;
    int count = 0;

    Cheapest (a, n, min, cheapest, max_cheap, count);

    for (int i = 0; i < count; i++) {
        printf("%d ", cheapest[i]);
    }
    





    return 0;
}