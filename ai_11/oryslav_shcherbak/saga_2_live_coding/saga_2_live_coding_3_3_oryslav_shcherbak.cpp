#include <cstdio>
#include <iostream>
using namespace std;

void search(int* arr, int n, int*& min, int*& max){
    min = arr;
    max = arr;
    for(int* p = arr; p < arr+n;p++){
        if(*p < *min){
            min = p;
        }
        if(*p >= *max){
            max = p;
        }
    }
}

int main(){
    int n;
    scanf("%d", &n);
    if(n < 1 || n > 1000){
        return 1;
    }

    int* arr = new int[n];
    for(int* p = arr; p < arr+n; p++){
        scanf("%d", p);
        if(*p < 1 || *p > 1000){
            delete[] arr;
            return 1;
        }
    }
    int *min;
    int *max;
    search(arr,n,min,max);
    printf("%d %d\n", *min, (int)(min-arr+1));
    printf("%d %d\n", *max, (int)(max-arr+1));
    int count = 0;
    for(int* p = arr; p < arr+n;p++){
        if(*p == *min){
            count++;
        }
    }
    printf("%d\n", count);
    while(min < max){
        int temp = *min;
        *min = *max;
        *max = temp;
        min++;
        max--;
    }
    for(int* p = arr; p < arr + n; p++){
        printf("%d ", *p);
    }
    delete[] arr;
    return 0;
}