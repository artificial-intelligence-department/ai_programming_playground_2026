#include <stdio.h>

int main()
{

    int w, p, c = 0;
    scanf("%i %i", &w, &p);

    if (w < 1 || w > 65535 || p < 1 || p > 65535)
    {
        printf("You entered invalid value\n");
        return 1;
    }

    unsigned int price = w * p / 1000;

    printf("%04X %04X %06X\n", w, p, price);

    int tmp = w;
    while (tmp > 0)
    {
        c += (tmp % 16);
        tmp /= 16;
    }
    while (p > 0)
    {
        c += (p % 16);
        p /= 16;
    }
    while (price > 0)
    {
        c += (price % 16);
        price /= 16;
    }

    c %= 16;

    switch (c)
    {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        printf("%i\n", c);
        break;
    case 10:
        printf("A\n");
        break;
    case 11:
        printf("B\n");
        break;
    case 12:
        printf("C\n");
        break;
    case 13:
        printf("D\n");
        break;
    case 14:
        printf("E\n");
        break;
    case 15:
        printf("F\n");
        break;
    default:
        printf("Something went wrong...\n");
        break;
    }

    switch (w / 10000)
    {
    case 0:
    case 1:
        printf("BAG\n");
        break;
    case 2:
    case 3:
        printf("BOX\n");
        break;
    default:
        printf("CRATE\n");
        break;
    }

    return 0;
}