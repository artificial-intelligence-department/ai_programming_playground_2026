#include <stdio.h>
void findminmax(int* a, int n, int*& minp, int*&maxp) {
    minp = maxp = a;
    for(int* p = a + 1; p < a + n; p++) {
        if(*p < *minp) minp = p;
        if(*p >= *maxp) maxp = p;

    }
}
int main() {
    int n;
    scanf("%d", &n);

    int* a = new int[n];
    for (int* p = a; p< a +n; p++) {
        scanf("%d", p);
    }

    int *minp, *maxp;
    findminmax(a, n, minp, maxp);
    int minVal = *minp;
    int maxVal = *maxp;
    int minPos = (minp - a) + 1;
    int maxPos= (maxp - a) + 1;

    int cnt =0;
    for(int* p = a; p< a + n; p++) {
        if(*p == minVal) cnt++;
    }
    int *l = (minp < maxp) ? minp : maxp;
    int *r = (minp < maxp) ? maxp : minp;
    while(l <r) {
        int t= *l;
        *l = *r;
        *r = t;
        l++;
        r--;
    }

    printf("%d %d\n", minVal, minPos);
    printf("%d %d\n", maxVal, maxPos);
    printf("%d\n", cnt);

    for (int* p =a; p < a+ n; p++) {
        if ( p != a) printf(" ");
        printf("%d", *p);
    }
    printf("\n");

    delete[] a;
    return 0;
}