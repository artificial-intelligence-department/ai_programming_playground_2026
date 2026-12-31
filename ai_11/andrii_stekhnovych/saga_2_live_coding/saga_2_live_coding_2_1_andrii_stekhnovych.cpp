#include <iostream>
using namespace std;
int main() {
    long n;
    if(!(scanf("%8lX", &n))) {
        printf("Incorrect input!");
        return 1;
    }
    unsigned int a = (n>>24)&0xFF;
    unsigned int b = (n>>16)&0xFF;
    unsigned int d = (n)&0xFFFF;
    int hrn = d/100;
    int kop = d%100;
    long sum = d*b;
    int sum_hrn = sum/100;
    int sum_kop = sum%100;
    printf ("%u %u\n", a, b);
    printf ("%u.%02u\n", hrn, kop);
    printf ("%u.%02u\n", sum_hrn, sum_kop);
    switch (hrn/100) {
        case 0: case 1: case 2: printf("CHEAP\n"); break;
        case 3: case 4: case 5: printf("PREMIUM\n"); break;
        default: printf("LUXURY\n"); break;
    }
    return 0;
}