#include <stdio.h>

using namespace std;

void find_min(int* arr, int len, int &w, int&idx){
    int min = arr[0];
    int id = 1;
    int cnt = 0;
    for (int* i = arr; i<arr+len; i++){
        cnt++;
        if (*i<min) {
            min = *i;
            id = cnt;
        }   
    }
    w = min;
    idx = id;
}

void find_max(int* arr, int len, int &w, int&idx){
    int max = arr[0];
    int id = 1;
    int cnt = 0;
    for (int* i = arr; i<arr+len; i++){
        cnt++;
        if (*i>=max) {
            max = *i;
            id = cnt;
        }   
    }
    w = max;
    idx = id;
}

void reverse_arr(int *arr, int l, int r){
    if (l>r) reverse_arr(arr, r, l);
    else while(l<r){
        int temp = arr[l];
        arr[l] = arr[r];
        arr[r] = temp;
        l++;
        r--;
    }
}

int main(){
    int n;
    if(scanf("%d", &n)!=1 || n<1 || n>1000){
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

    int maxW, minW, maxID, minID;
    find_max(arr, n, maxW, maxID);
    find_min(arr, n, minW, minID);

    printf("%d %d\n%d %d\n", minW, minID, maxW, maxID);

    int cnt = 0;
    for (int *i = arr;i<arr+n;i++){
        if (*i==minW) cnt++;
    }
    reverse_arr(arr, minID-1, maxID-1);
    printf("%d\n", cnt);

    for (int *i = arr; i<arr+n; i++){
        printf("%d ", *i);
    }
    printf("\n");

    delete[] arr;

    return 0;
}