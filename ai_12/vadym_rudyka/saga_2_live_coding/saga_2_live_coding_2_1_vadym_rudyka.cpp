#include <cstdio>

using namespace std;

int main(){
    unsigned int n;
    scanf("%X", &n);
    unsigned int shelf, amount, price;
    shelf = n /16/16/16/16/16/16;
    amount = (n/16/16/16/16)%(16*16);
    price = n % (16*16*16*16);

    printf("%u %u\n", shelf, amount);
    printf("%u.%02u\n", price/100, price%100);
    printf("%u.%02u\n", price*amount/100, (price*amount)%100);

    unsigned int hrn = price / 100;
    switch (hrn/100)
    {
    case 0:
        printf("CHEAP\n");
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