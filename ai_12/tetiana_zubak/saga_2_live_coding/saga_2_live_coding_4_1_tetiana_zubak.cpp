#include <cstdio>
#include <cctype>

using namespace std;

int main(){
    int num, kg, num1, num2, zone, pay, price;
    if(scanf("%8X %d", &num, &kg) != 2 || !(kg >= 1 && kg <= 1000)){
        printf("Error\n");
        return 0;
    }
    char err;
    while(scanf("%c", &err) == 1 && err !='\n'){
        if(!isspace(err)){
            printf("Error\n");
            return 0;
        }
    }

    num1 = (num >> 16) & 0xFFFF;
    num2 = num & 0xFFFF;
    zone = (num1 - num2) / 1000;
    if(zone < 0) zone = -zone;

    switch(zone){
        case 0: 
        pay = 3000;
        break;
        case 1: 
        pay = 5000;
        break;
        case 2:
        case 3: 
        pay = 8000;
        break;
        default: pay = 12000;
    }
    price = pay + kg*200;
    if(num1/1000 != num2/1000) price += 1500;

    printf("%d %d\n%d\n%d\n", num1, num2, zone, price);

    return 0;
}