#include <stdio.h>

using namespace std;

int main(){
    unsigned int w, p;
    if (scanf("%d %d", &w, &p)!=2 || w<1 || w>65535 || p<1 || p>65535){
        printf("incorrect input\n");
        return 0;
    }

    long long total = static_cast<long long>(w)*p/1000;

    printf("%04X %04X %06X\n", w, p, static_cast<unsigned int>(total));

    int mod = 0;
    int cur = w;
    while(cur>0){
        mod+=cur%16;
        cur/=16;
    }
    cur = p;
    while(cur>0){
        mod+=cur%16;
        cur/=16;
    }
    cur = total;
    while(cur>0){
        mod+=cur%16;
        cur/=16;
    }

    printf("%X\n", (mod%16));

    int type = total/20000;

    switch(type){
    case 0:
        printf("BAG\n");
        break;
    case 1:
        printf("BOX\n");
        break;
    case 2:
    case 3:
        printf("CRATE\n");
        break;
    default:
        printf("unknown type\n");
    }

    return 0;
}