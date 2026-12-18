#include <iostream>
#include <cstdio>
using namespace std;

int main(){
    unsigned int c;
    scanf("%u", &c);

    printf("%04X\n", c);

    int one = 0;

    

    if(one%2 == 0){
        printf("EVEN\n");
    }else printf("ODD\n");

    
    return 0;
}