#include <iostream>
#include <cstdio>
using namespace std;
int sixteen(unsigned long long num)
{
    int sum = 0;
    while (num > 0)
    {
        sum += num % 16;
        num /= 16;
    }
    return sum;
}
int main()
{
    unsigned long long w, p;
    scanf("%llu", &w);
    if (w < 1 || w > 65535)
    {
        return 0;
    }
    scanf("%llu", &p);
    if (p < 1 || p > 65535)
    {
        return 0;
    }

    unsigned long long cost = (w * p) / 1000;
    printf("%04llX, %04llX %06llX \n ", w, p, cost);

    int control = (sixteen(w) + sixteen(p) + sixteen(cost)) % 16;
    printf("%X \n", control);
    int pack = 0;
    if (w < 20000)
    {
        pack = 1;
    }
    else if (w >= 20000 && w < 40000)
    {
        pack = 2;
    }
    else if (w >= 4000)
    {
        pack = 3;
    }

    switch (pack)
    {
    case 1:
        printf("BAG\n");
        break;
    case 2:
        printf("BOX\n");
        break;
    case 3:
        printf("CRATE\n");
        break;
    }

    return 0;
}