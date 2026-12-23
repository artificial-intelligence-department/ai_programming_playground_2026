#include <iostream>
#include <cstdio>
using namespace std;

int main (){
    int w;
    int code;
    if (scanf("%d", &w) != 1 || w < 1 || w > 1000){
        printf("ERROR");
        return 0;
    }
    if (scanf("%X", &code) != 1){
        printf("ERROR");
        return 0;
    }
    printf("%d", code);
    int count = 0;
    int m;
    switch(count){
        case 0: m = 3000; break;
        case 1: m = 5000; break;
        case 2:
        case 3: m = 8000; break;
        default: m = 12000; break;
    }
    return 0;
}
