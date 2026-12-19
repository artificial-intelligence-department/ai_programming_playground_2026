#include <iostream>
using namespace std;

int main() {
    int c;
    if(!(scanf("%d", &c))) {
        printf("Не валідне значення!\n");
        return 1;
    }
    if(c < 0 || c > 65535) {
        printf("Значення має бути в межах від 0 до 65535\n");
        return 1;
    }
    printf("%02X%02X\n", c >> 8 , (c%256));
    printf("%02X\n", c >> 8 ^ (c%256));
    int binar;
    int c1 = c;
    while(c1 > 0) {
        if((c1 % 2) == 1) binar++;
        c1 = c1 / 2;
    }
    if((binar % 2) == 0) {
        printf("EVEN\n");
    }
    else {
        printf("ODD\n");
    }
    printf("%02X%02X\n", c%256 , c >> 8);
    return 0;
}