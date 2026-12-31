#include <cstdio>
#include <iostream>
using namespace std;

int sum(int n){
    int sum = 0;
    while(n>0){
        sum += n%16;
        n /= 16;
    }
    return sum;
}

int main(){
    int w, p;
    cin >> w >> p;
    if(w<1 || w >65535 || p < 1 || p > 65535 || cin.fail()){
        return 1;
    }
    int cost = (long long)w * p / 1000;
    printf("%04X %04X %06X\n", w, p, cost);
    int controlna = (sum(w) + sum(p) + sum(cost)) % 16;
    printf("%X\n", controlna);
    switch(w/20000){
        case 0:
            printf("BAG\n");
            break;
        case 1:
            printf("BOX\n");
            break;
        default:
            printf("CREATE\n");
            break;
    }
    return 0;
}