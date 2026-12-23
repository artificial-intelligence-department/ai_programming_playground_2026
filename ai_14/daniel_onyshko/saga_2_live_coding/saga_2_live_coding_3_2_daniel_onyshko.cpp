#include <stdio.h>

int count(int a[], int l, int r, int X) {
    if (l > r) return l;
    int m = (l + r) / 2;
    if (a[m] >= X) return count(a, m + 1, r , X);
    return count(a, l, m - 1, X);
}
int fir(int a[], int l, int r, int X) {
    if (l > r) return -1;
    int m = (l + r) / 2;
    if(a[m] == X) {
        int left = fir(a, l, m - 1, X);
        return left != -1 ? left : m;
    }
    if(a[m] > X) return fir(a, m + 1, r, X);
    return fir(a, l, m - 1, X);
}
int sum(int a[], int k) {
    if( k <= 0) return 0;
    return a[k-1] + sum(a, k - 1);
}

int main() {
    int n, X;
    scanf("%d %d", &n, &X);
    int a[2000];
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }
    int cnt = count(a, 0 , n - 1, X);
    int idx = fir(a, 0 , n-1, X);
    int total = sum(a,cnt);

    printf("%d\n", cnt);
    printf("%d\n", idx == -1 ? 0 : idx + 1);
    printf("%d\n", total);

    return 0;

}