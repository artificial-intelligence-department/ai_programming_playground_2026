#include <iostream>

using namespace std;

int main () {
    int w, p;
    cin >> w >> p;

    long long cost = (1LL *w * p) / 1000;

    printf("%04X %04X %06llX\n", w, p, cost);

    int sum = 0;

        int tw = w;
        while (tw > 0) {
            sum += tw % 16;
            tw /=16;
        }
        int tp = p;
        while (tw > 0) {
            sum += tp % 16;
            tp /= 16;
        }
        long long tcost = cost;
        while (tcost > 0 ) {
            sum += tcost % 16;
            tcost /= 16;
        }
        
    printf ("%X\n", sum % 16 );

    switch(w / 20000) {
        case 0:
            printf("BAG\n");
            break;
        case 1: 
            printf("BOX\n");
            break;
        default:
            printf("CRATE\n");
            break;
    }
    return 0;
}