#include <cstdio>

using namespace std;

int main() {
    int h;
    int y;
    int m;
    
    if (scanf("%x %d %d", &h, &y, &m) != 3) return 1;

    int ProductionYear = 2000 + ((h >> 16) & 0xFF);
    int ProductionMonth = (h >> 8) & 0xFF;
    int LifeExpentancy = h & 0xFF;

    if (y < 2000 || y > 2300 || m < 1 || m > 12) return 1;

    int expireMonths = ProductionYear * 12 + (ProductionMonth - 1) + LifeExpentancy;
    int expireYear = expireMonths / 12;
    int expireMonth = expireMonths % 12 + 1;

    int currentMonth = y * 12 + (m - 1);


    printf("%02d.%04d\n", ProductionMonth, ProductionYear);

    printf("%02d.%04d\n", expireMonth, expireYear);

    if (currentMonth <= expireMonths) printf("OK\n");
    else printf("EXPIRED\n");

    switch (ProductionMonth)
    {
    case 1:
        printf("WINTER\n");
        break;
    case 2:
        printf("WINTER\n");
        break;
    case 3:
        printf("SPRING\n");
        break;
    case 4:
        printf("SPRING\n");
        break;
    case 5:
        printf("SPRING\n");
        break;
    case 6:
        printf("SUMMER\n");
        break;
    case 7:
        printf("SUMMER\n");
        break;
    case 8:
        printf("SUMMER\n");
        break;
    case 9:
        printf("AUTUMN\n");
        break;
    case 10:
        printf("AUTUMN\n");
        break;
    case 11:
        printf("AUTUMN\n");
        break;
    case 12:
        printf("WINTER\n");
        break;
    default:
        break;
    }

    return 0;
}