#include <iostream>
using namespace std;
int binary_search(int* arr, int low, int high){
    if(high == low){
        return arr[low];
    }
    int mid = low + (high - low) / 2;
    if(arr[mid] > arr[high]){
        return binary_search(arr,mid+1,high);
    }
    else{
        return binary_search(arr,low,mid);
    }
}
int sum(int *arr,int n, int i =0){
    if(i == n){
        return 0;
    }
    return arr[i] + sum(arr,n,i+1);
}


int main(){
    int n,p;
    cin >> n >> p;
    int *arr = new int[n]();
    int *new_arr = new int[n]();
    for (int i = 0; i < n; i++)
    {
        cin>>arr[i];
        if(arr[i] >= p){
            new_arr[i] = arr[i];
        }
    }
    int index = 0;
    for (int i = 0; i < n; i++)
    {
        if(arr[i] == p){
            index = i;
            break;
        }
    }
    int arr_sum = sum(new_arr,n);
    int count = 0;
    while(n > 0){
        if(p <= binary_search(arr,n-1,0)){
            count++;
        }
        n--;
    }
    cout << count << endl << ((index > 0) ? index+1 : 0) << endl << arr_sum;
    delete[] arr;
    delete[] new_arr;
    return 0;
}