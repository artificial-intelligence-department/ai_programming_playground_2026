#include <iostream>
#include <cstdio>
using namespace std;

void toBin (int n){
    if ( n > 0 ){
        toBin (n / 2);
    }
    printf ( "%d", n % 2);
}

int main (){
    int m;
    int f;
    
    if (scanf("%d", m) != 1 ){
        printf ("Error");
        return 0;
    }
    int f = toBin(m);
    printf("%04d\n", f);
    
    return 0;
}
