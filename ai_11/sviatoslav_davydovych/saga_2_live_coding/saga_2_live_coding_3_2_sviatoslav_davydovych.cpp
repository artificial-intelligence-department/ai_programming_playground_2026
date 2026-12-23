#include <stdio.h>

using namespace std;

int scroll_right(int *arr, int len, int cur){
    int n = arr[cur];
    int k = cur;
    while(k<len && k>=0 && arr[++k]==n);
    return k-1;
}

int scroll_left(int *arr, int len, int cur){
    int n = arr[cur];
    int k = cur;
    while(k<len && k>=0 && arr[--k]==n);
    return k+1;
}

int calc_require_rec(int *arr, int len, int X, int cur = 0){
    if (arr[0]<X) return 0;
    if (cur>=len) return len;

    if (arr[cur]==X) return scroll_right(arr, len, cur)+1;

    if (arr[cur]<X) return calc_require_rec(arr, len, X, cur/2);
    if (arr[cur]>X) return calc_require_rec(arr, len, X, (len+cur)/2+1);

    return -1;
}

int calc_w_rec(int *arr, int len, int X, int i = 0){
    if (i>=len || arr[i]<X) return 0;;
    return arr[i]+calc_w_rec(arr, len, X, i+1);
}

int main(){
    int n, X;
    if (scanf("%d %d", &n, &X)!=2 || n<1 || n>2000 || X<1 || X>1000){
        printf("incorrect input\n");
        return 0;
    }

    int *arr = new int[n];

    for (int i = 0; i<n; i++){
        if (scanf("%d", &arr[i])!=1 || arr[i]<1 || arr[i]>1000){
            printf("incorrect input\n");
            delete[] arr;
            return 0;
        }
    }

    if (arr[0]<X){
        printf("0\n0\n0\n");
    }
    else {
        int fID = calc_require_rec(arr, n, X, 0);
        printf("%d\n%d\n%d", fID, scroll_left(arr, n, fID-1)+1, calc_w_rec(arr, n, X, 0));
    }
    delete[] arr;
    return 0;
}