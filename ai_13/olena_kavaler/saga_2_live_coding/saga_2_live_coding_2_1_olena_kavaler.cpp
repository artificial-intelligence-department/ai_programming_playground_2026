#include <iostream>
#include <cstdio>
using namespace std;

int main() {

    unsigned int code;
    if (scanf("%x", &code) != 1) {
        return 1;
    }

    int d[8];
    for (int i = 7; i >= 0; i--) {
        d[i] = code % 16;
        code = code / 16;
    }

    int shelf = d[0] * 16 + d[1];
    int count = d[2] * 16 + d[3];
    int price = 0;

    for (int i = 4; i < 8; i++) {
        price = price * 16 + d[i];
    }

    int total = price * count;

    printf("%d %d\n", shelf, count);
    printf("%d.%02d\n", price / 100, price % 100);
    printf("%d.%02d\n", total / 100, total % 100);

    int hr = price / 100;

    switch (hr / 100) {
        case 0: printf("CHEAP\n");
        break;
        case 1:
        case 2:
        printf("MEDIUM\n");
        break;
        case 3:
        case 4:
        case 5:
        printf("PREMIUM\n");
        break;
        default: 
        printf("LUXURY\n");
        break;
    }



    return 0;
}