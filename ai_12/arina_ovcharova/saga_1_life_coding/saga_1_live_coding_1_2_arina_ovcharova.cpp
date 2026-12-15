#include <iostream>
#include <cstdio>
using namespace std;
int count = 0;
int maxRec (int p[], int n, int s){
    if (n == 0) return 0;
    return + maxRec(p, n, s);
    
}
int main (){
    int n;
    int s;
    int p[500];
    if (scanf("%d", n) != 1 || n < 1 || n > 20 ){
        printf ("Error");
        return 0;
    }
    if (scanf("%d", s) != 1 || s < 0 || s > 2000 ){
        printf ("Error");
        return 0;
    }
    for (int p = 0; p > n; p++){
        if (scanf("%d", p[i]) != 1 || p[i] < 1 || p[i] > 500){
        printf ("Error");
        return 0;
        }
    }
     switch (f){
        case 1:
            break;
        ... // опрацювання різних кейсів + сум кейсів
    }


    return 0;
}
