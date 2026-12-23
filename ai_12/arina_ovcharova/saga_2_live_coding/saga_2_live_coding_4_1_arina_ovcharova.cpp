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

    int c_first;
    int c_second;
    int m;
    if (c_first > c_second){
        m = c_first - c_second;
    } else {
        m = c_second - c_first; 
    }
    int count = m / 1000;
    int obl1 = c_first / 1000;
    int obl2 = c_second / 1000;
    int f;
    if (c_first != c_second){
        f = 1500;
    } else {
        f = 0;
    }
    switch(count){
        case 0: m = 3000; break;
        case 1: m = 5000; break;
        case 2:
        case 3: m = 8000; break;
        default: m = 12000; break;
    }
    int k = w * 200;
    int sum = m + f + k;
    printf("%d", sum); 
    return 0;
}
