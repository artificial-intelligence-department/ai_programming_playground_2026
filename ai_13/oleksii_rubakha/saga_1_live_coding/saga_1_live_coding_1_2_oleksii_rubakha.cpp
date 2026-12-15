#include <iostream>

int rec(int arr[], int n, int s, int i = 0){
    if (i == n) return 0;
    if(i+arr[i++]>s) return 0;
    return i + rec(arr, arr[i++], s);
}

int main(){
    int n, s; std::cin>>n>>s;
    int arr[21];
    for (int i = 0; i<n; i++){
        std::cin>>arr[i];
    }
    int min = 0;
    std::cout<<rec(arr, n, s)<<"\n"<<min;
    return 0;
}