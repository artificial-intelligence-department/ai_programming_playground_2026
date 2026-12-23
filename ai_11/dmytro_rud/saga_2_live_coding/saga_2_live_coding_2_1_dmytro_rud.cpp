#include<cctype>
#include<cstdio>

using namespace std;

int main() {
    long long x;
    if (!(scanf("%X",&x)) || x < 0) {
        printf("error");
        return 1;
    }
    long long c = 1;
    c = c << 4*4;
    c -= 1;
    long long b = 1;
    b = b << 4*2;
    b -=1;
    long long a = 1;
    a = a << 4*2;
    a -=1;

    c = c & x;
    x = x >> 4*4;
    b = b & x;
    x = x >> 4*2;
    a = a & x;

    if ( a < 0 || b < 0 || c < 0) {
        printf("error");
        return 1;
    }

    double cf = c / 100.0;
    printf("%u %u\n",a,b);
    printf("%.2f\n",cf);
    double sum = cf * b;
    printf("%.2f\n",sum);

    int choose = 0;

    if (cf < 100) {
        choose = 1;
    }
    else if (cf < 300) {
        choose = 2;
    }
    else if (cf < 600) {
        choose = 3;
    }
    else {
        choose = 4;
    }
    switch(choose) {
        case 1:
            printf("CHEAP\n");
            break;
        case 2:
            printf("MEDIUM\n");
            break;
        case 3:
            printf("PREMIUM\n");
            break;
        case 4:
            printf("LUXURY\n");
            break;
    }

}