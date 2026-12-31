#include <iostream>

using namespace std;
int binSearch(int *arr, int X, int &start_idx, int &end_idx, int start, int end){
    
    if(arr[end]>=X){
        start_idx = start;
        end_idx= end;
    }
    if(arr[end]<X){
        return (arr,X, start_idx, end_idx,start, end/2);
    }
}
int main(){
    int n,X;
    cin>>n>>X;
    int arr[2000]= {};
    for(int i =0; i<n; i++){
        cin>>arr[i];
    }
    int start_idx = 0;
    int end_idx = 0;
    binSearch(arr,X,start_idx,end_idx, 0, n-1);
    int count = end_idx-start_idx;

}