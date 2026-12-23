#include <cstdio>

int customFibonacci(int desiredDay, int prev, int curr) {
    int day = 1;
    if (day == desiredDay) return curr;
    int next = prev + curr;
    prev = curr;
    curr = next;
    day++;
    customFibonacci(desiredDay, prev, curr);
    return curr;
}  

int main() {
    int a, b, M, n;
    scanf("%d %d %d %d", &a, &b, &M, &n);

    int lastDayDose = customFibonacci(n, a, b);
    if (lastDayDose > M) lastDayDose = M;

    printf("%d ", lastDayDose);
}