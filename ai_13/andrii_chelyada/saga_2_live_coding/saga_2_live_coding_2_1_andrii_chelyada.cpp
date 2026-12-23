#include <iostream>
#include <cstdio>

using namespace std;

int main(){
    int bit1 = 3;
    int bit2 = 5;
    long long art;
    scanf("%llX", &art);

    int rest = art / 0x10000;
    int num = rest / 0x100;
    int quantity = rest % 0x100;
    int price = art % 0x10000;
    int total = price * quantity;


    int hrnTotal = total / 100;
    int kopTotal = total % 100;
    int hrn = price / 100;
    int kop = price % 100;
    int priceCategory;
    if(hrn < 100){
        priceCategory = 1;
    }
    else if(hrn >= 100 && hrn <= 299){
        priceCategory = 2;
    }
    else if(hrn > 299 && hrn <= 599){
        priceCategory = 3;
    }
    else if(hrn > 599){
        priceCategory = 4;
    }

    printf("%d %d\n", num, quantity);
    printf("%d.%02d\n", hrn, kop);
    printf("%d.%02d\n", hrnTotal, kopTotal);

    switch(priceCategory){
        case 1:
            printf("CHEAP");
            break;
        case 2:
            printf("MEDIUM");
            break;
        case 3:
            printf("PREMIUM");
            break;
        case 4:
            printf("LUXURY");
            break;
    }


    return 0;
}