#include <stdio.h>

int sum(long long n) {
    int s =0;
    while (n>0) {
        s += n% 16;
        n /= 16;

    }
return s;
}

int main() {
    long long w, p;
    scanf("%lld %lld", &w, &p);

    long long cost = w * p / 1000;
    printf("%04llX %04llX %06llX\n", w, p, cost);
    printf("%X\n", (sum(w) + sum(p) + sum(cost)) % 16);

    switch (w /20000) {
        case 0: printf("BAG\n");
        break;
        case 1: printf("BOX\n");
        break;
        default: printf("CRATE\n");
        break;
    }
    return 0;
}