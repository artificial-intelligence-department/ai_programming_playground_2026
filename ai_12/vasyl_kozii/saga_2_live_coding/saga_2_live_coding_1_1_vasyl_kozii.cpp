#include <iostream>
#include <cstdio>
#include <cmath>
using namespace std;
int main()
{
    int h;
    if(!(scanf("%x", &h)) || h>=pow(16, 6))
    {
        cout <<"Неправильний ввід, вибачте";
        return 0;
    }
    int y, m;
    if(!(scanf("%d", &y)) || y<2000 || y>2300)
    {
        cout <<"Неправильний ввід, вибачте";
        return 0;
    }
    if(!(scanf("%d", &m)) || m<1 || m>12)
    {
        cout <<"Неправильний ввід, вибачте";
        return 0;
    }
    int time_to_experation, month_made, year_made;
    time_to_experation=h%256;
    h=h/256;
    month_made=h%256;
    h=h/256;
    year_made=h+2000;
    printf("%02d.%4d\n", month_made, year_made);
    int experation_time=year_made*12+month_made+time_to_experation;
    int experation_year=experation_time/12;
    int experation_month=experation_time%12;
    int now_time=y*12+m;
    printf("%02d.%4d\n", experation_month, experation_year);
    if(now_time<=experation_time)
    {
        printf("OK\n");
    }
    else
    {
        printf("EXPIRED\n");
    }
    switch(month_made)
    {
        case 1:{printf("WINTER"); break;}
        case 2:{printf("WINTER"); break;}
        case 3:{printf("SPRINGR"); break;}
        case 4:{printf("SPRING"); break;}
        case 5:{printf("SPRING"); break;}
        case 6:{printf("SUMMER"); break;}
        case 7:{printf("SUMMER"); break;}
        case 8:{printf("SUMMER"); break;}
        case 9:{printf("AUTUMN"); break;}
        case 10:{printf("AUTUMN"); break;}
        case 11:{printf("AUTUMN"); break;}
        case 12:{printf("WINTER"); break;}
    }
}