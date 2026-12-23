#include <cstdio>
using namespace std;
int main()
{
    int hex, year, currentMonth;
    scanf("%x%d%d", &hex, &year, &currentMonth);
    if(year < 2000 || year > 2300){
        printf("Введено невалідні дані.\n");
        return 1;
    }
    else if(currentMonth < 1 || currentMonth > 12){
        printf("Введено невалідні дані.\n");
        return 1;
    }
    int tmp1 = hex;
    int tmp4  =hex;
    hex = (hex >> 16);
    int y = hex + 2000;
    tmp1 = (tmp1 >> 8);
    tmp1 -= (hex << 8);
    int m = tmp1; 
    int tmp2 = (tmp1 << 8);
    int tmp3 = tmp4 - (hex << 16);
    int exp = tmp3 - tmp2;
    printf("%02d.%d\n",m, y);
    printf("%02d.%d\n", exp, year);
    double year1 = exp/12.0;
    double year2 = m/12.0;
    year1 += y;
    year2 += year;
    if(year1 < year2)
    {
        printf("OK\n");
    }
    else{
        printf("EXPIRED\n");
    }
    int seasonOfYear = 12/m;
    switch (seasonOfYear)
    {
        case 1:
        printf("AUTUMN\n");
        break;
        case 4:
        printf("AUTUMN\n");
        break;
    case 3:
        case 6:
        printf("WINTER\n");
        break;
        printf("SPRING\n");
        break;
        case 2:
        printf("SPRING\n");
        break;
        case 0:
        printf("AUTUMN\n");
        case 12:
        printf("WINTER\n");
        break;
    }
}