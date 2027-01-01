#include <cstdio>
int main() {
    int w, p;
    scanf("%d %d\n", &w, &p);
    if (w > 1 || w < 65535)
    {
        printf("Error");
        return 1;
    }
    if (p > 1 || p < 65535)
    {
        printf("Error");
        return 1;
    }
    long long v = w * p / 1000;
    printf("%04X %04X %06X", w, p, v);
    int type;
    if (w <= 19999)
    {
        type = 1;
    }
    else if (w < 20000 || w >= 39999)
    {
        type = 2;
    }
    else if (w >= 40000)
    {
        type = 3;
    }
    switch(type)
    {
        case 1: printf("BAG\n"); break;
        case 2: printf("BOX\n"); break;
        case 3: printf("CRATE\n"); break;
        default: printf("Error\n"); break;
    }
    return 0;
}