#include <cstdio>

using namespace std;

void findMinMAx(int* arr, int n, int &min_idx, int &max_idx){
    for (int i = 0; i<n; i++){
        if (arr[i]<arr[min_idx]) min_idx=i;
        if (arr[i]>=arr[max_idx]) max_idx=i;
    }
}
void swap (int& a, int &b){
    int t = a;
    a = b;
    b=t;
}
void reverse(int*&arr, int start, int end){
    int k = (start+end)/2;
    for (int j = start; j<k; j++){
        swap(arr[j],arr[end-j]);
    }
    
}
int main(){

    int n;
    do{
    scanf("%d", &n);
    }while(n<1 || n>1000);
    int *arr = new int[n];
    for(int i = 0; i<n;i++){
        scanf("%d", &arr[i]);
    }
    int min_idx = 0; 
    int max_idx = 0;
    findMinMAx(arr,n,min_idx,max_idx);
    int min = arr[min_idx];
    int max = arr[max_idx];
    int count_min=0;
    for(int i = 0; i<n;i++){
        if(arr[i]==min) count_min++;
    }
    
    if (min_idx>max_idx){
        reverse(arr, max_idx, min_idx);
    }else{
        reverse(arr, min_idx, max_idx);
    }
    printf("%d %d\n", min, min_idx+1);
    printf("%d %d\n%d\n", max, max_idx+1, count_min);
    for (int i =0; i<n; i++){
        printf("%d ", arr[i]);
    }
    delete[] arr;
    arr = nullptr;
}