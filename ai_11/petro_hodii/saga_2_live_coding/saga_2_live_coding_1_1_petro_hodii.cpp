#include <cstdio>

using namespace std;

int main(){
    int num;
    int currYear;
    int currMonth;

    if(!scanf("%X", &num)){return 1;}
    if(!scanf("%d", &currYear)){return 1;}
    if(!scanf("%d", &currMonth)){return 1;}
    if(num < 0 || currYear < 0 || currMonth < 0){return 1;}

    int prud = num % 16;
    num /= 256;
    int month = num % 16;
    num /= 256;

    printf("%02d.%d\n",month,2000+num);
    printf("%02d.%d\n",(month+prud)%12,2000+num+(month+prud)/12);
    if(currMonth <= (month+prud)%12 && currYear <= 2000+num+(month+prud)/12){
        printf("OK\n");
    }
    else{
        printf("EXPIRED\n");
    }

    switch(month){
        case 12:
        case 1:
        case 2:
            printf("WINTER\n");
            break;
        case 3:
        case 4:
        case 5:
            printf("SPRING\n");
            break;
        case 6:
        case 7:
        case 8:
            printf("SUMMER\n");
            break;
        case 9:
        case 10:
        case 11:
            printf("AUTUMN\n");
            break;
    }

    return 0;
}