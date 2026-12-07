#include <iostream>

// Критерій 12. в коді використано рекурсивну функцію
double calcNext(double lastR, int n) {
    if (n == 1) return lastR / (lastR + 2.0);
    return calcNext(lastR / (lastR + 1.0) + 2.0, n-1);
}

int main() {
    int n; scanf("%d", &n);

    printf("%10.8lf", calcNext(3.0, n));

    return 0;
}