#include <cstdio>
#include <cmath>

using namespace std;

const int YEAR_MAX = 2300;
const int YEAR_MIN = 2000;
const int MONTH_MAX = 12;
const int MONTH_MIN = 1;

int hexToDec(int hex);
bool validInt(int &value, int max, int min);

int main()
{
    int hex;
    int input = scanf("%6X", &hex);
    if(input == 0 || input == -1)
    {
        printf("Некоректне введення!\n");
        return 1;
    }

    int hex1 = YEAR_MIN + hexToDec(hex / (int)pow(16, 4) % (int)pow(16, 2));
    int hex2 = hexToDec((hex / (int)pow(16, 2)) % (int)pow(16, 2));
    int hex3 = hexToDec(hex % (int)pow(16, 2));

    if(hex2 > MONTH_MAX || hex2 < MONTH_MIN) 
    {
        printf("Місяць виробництва не менше, ніж %d, і не більше, ніж %d!\n", MONTH_MIN, MONTH_MAX);
        return 1;
    } 

    int year, month;
    if(!validInt(year, YEAR_MAX, YEAR_MIN))
    {
        printf("Поточний рік не менше, ніж %d, і не більше, ніж %d!\n", YEAR_MIN, YEAR_MAX);
        return 1;
    }
    if(!validInt(month, MONTH_MAX, MONTH_MIN))
    {
        printf("Поточний місяць не менше, ніж %d, і не більше, ніж %d!\n", MONTH_MIN, MONTH_MAX);
        return 1;
    }

    int year_end = hex1 + (hex2 + hex3) / MONTH_MAX;
    int month_end = (hex2 + hex3) % MONTH_MAX;

    printf("%02d.%4d\n", hex2, hex1);
    printf("%02d.%4d\n", month_end, year_end);

    if(year > year_end) printf("EXPIRED\n");
    else if(year == year_end && month > month_end) printf("EXPIRED\n");
    else printf("OK\n");

    int season = 0;
    if(hex2 < 3 || hex2 == 12) season = 1;
    else if(hex2 < 6) season = 2;
    else if(hex2 < 9) season = 3;
    else season = 4;

    switch(season)
    {
        case 1:
            printf("WINTER\n");
            break;
        case 2:
            printf("SPRING\n");
            break;
        case 3:
            printf("SUMMER\n");
            break;
        case 4:
            printf("AUTUMN\n");
            break;
        default:
            printf("Не існує такої пори року!\n");
            break;
    }

    return 0;
}

int hexToDec(int hex)
{
    int dec = 0;
    dec = dec + (hex % (int)pow(16, 2));
    return dec;
}

bool validInt(int &value, int max, int min)
{
    long long m;
    int input = scanf("%lld", &m);
    if(input == 0 || input == -1) return false;
    if(m < min || m > max) return false;
    value = (int)m;
    return true;
}