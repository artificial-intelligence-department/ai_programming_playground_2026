#include <iostream>
#include <cstdio>
using namespace std;

int main(){
    unsigned int track = 0;
    long long w = 0;
 
    if(scanf("%x %lld", &track, &w) != 2 || w < 1 || w > 1001){
        printf("Неправильний ввід\n");
        return 0;
    }

    unsigned int from = track >> 16;
    unsigned int to = (track << 16) >> 16;
    long long diff = (long long)from - (long long)to;

    if(diff < 0){
        diff = -diff;
    }

    long long zones = diff/1000;
    long long basePrice = 0;

    switch(zones){
        case 0:
            basePrice = 3000;
            break;
        case 1:
            basePrice = 5000;
            break;
        case 2: case 3:
            basePrice = 8000;
            break;
        default:
            basePrice = 12000;
            break;
    }

    long long price = basePrice + w*200;
    unsigned int rFrom = from / 1000;
    unsigned int rTo = to / 1000;

    if(rFrom != rTo){
        price += 1500;
    }

    cout << from << " " << to << '\n';
    cout << zones << '\n';
    cout << price << '\n';

    return 0;
}