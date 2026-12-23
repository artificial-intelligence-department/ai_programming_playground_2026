#include <iostream>
#include<cstdio>

using namespace std;

int main (){
    unsigned int w , p;
    if(!(cin >> w >> p) || w < 1 || w > 65535 || p < 1 || p > 65535){
        printf("Error!\n");
        return 1;
    }
    long long price = w *p / 1000;

    printf("%04X %04X %06X\n", w, p ,price);

    int sum = 0;
    unsigned int tmp = w;

    while(tmp > 0){
        sum += tmp % 16;
        tmp /= 16;
    }

    tmp = p;

     while(tmp > 0){
        sum += tmp % 16;
        tmp /= 16;
    }

    tmp = price;

     while(tmp > 0){
        sum += tmp % 16;
        tmp /= 16;
    }

    unsigned int control = sum % 16;
    printf("%X\n", control);



    int type = w / 20000;

    switch (type)
    {
    case 0:
        printf("BAG\n");
        break;
    case 1:
        printf("BOX\n");
        break;
    case 2:
        printf("CRATE\n");
        break;
    default:
        break;    
    }

    return 0;
}