#include <iostream>
#include <cstdio>
using namespace std;

int main (){
    int code;
    int codet;
    if (scanf("%X%4X", &code, &codet) != 1){
        printf("ERROR");
        return 0;
    }
    printf("%d", codet);
}