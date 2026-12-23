#include <iostream>
#include <cstdio>
using namespace std;

int main (){
    int n;
    int x[100];
    int p;
    if (scanf("%d", &n) != 1 || n < 1 || n > 1000){
        printf("ERROR");
        return 0;
    }
    if (scanf("%d", &p) != 1 || p < 0 || p > 1000000){
        printf("ERROR");
        return 0;
    }
    for (int i = 0; i < n; i++){
        if (scanf("%d", &x[i]) != 1 || x[i] < 0 || x[i] > 1000000){
        printf("ERROR");
        return 0;
        }
    }
    int f = 0;
    int g;
    int index = 0;
    int sum = 0;
    if (p > x[0]){
            f = p - x[0];    
        } else {
            f = x[0] - p;
        }
    for (int i = 0; i < n; i++){
        if (p > x[i]){
            g = p - x[i] ;   
        } else {
            g = x[i] - p;
        }
        if (g < f){
            f = g;
            index = i;
        }
        
    }

    printf("%d\n", index+1);
    printf("%d\n", sum);
}
// 5 10
//12 40 8 10 30
