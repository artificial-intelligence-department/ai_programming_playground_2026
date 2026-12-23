#include <cstdio>
using namespace std;

void hexSum(int a,int b,int c) {
    int sum=0;

    for (int i=0; i<4; ++i) {
        sum+=a%16;
        a/=16;
    }
    for (int i=0; i<4; ++i) {
        sum+=b%16;
        b/=16;
    }
    for (int i=0; i<6; ++i) {
        sum+=c%16;
        c/=16;
    }

    printf("%X\n",sum%16);
}

int main() {
    int w = 0, p = 0;

    input:
    scanf("%d %d",&w,&p);

    if (w<1 || w>65535 || p<1 || p>65535) {
        goto input;
    }

    int sum = w*p/1000;

    printf("\n%04X %04X %06X\n", w,p,sum);
    hexSum(w,p,sum);

    switch (w/20000) {
    case 0:
        printf("BAG\n");
        break;
    case 1:
        printf("BOX\n");
        break;
    case 2:
        printf("CRATE\n");
        break;
    }

    return 0;
}