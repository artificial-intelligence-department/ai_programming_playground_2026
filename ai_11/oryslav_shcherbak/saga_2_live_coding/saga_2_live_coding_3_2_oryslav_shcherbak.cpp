#include <iostream>
using namespace std;

int count(int* arr, int left, int right, int x){
    if(left>right){
        return left;
    }
    int mid = (left + right) / 2;
    if(arr[mid] >= x){
        return count(arr, mid+1, right, x);
    }
    return count(arr, left, mid - 1, x);
}

int search(int* arr, int left, int right, int x, int first){
    if(left > right){
        return left;
    }
    int mid = (left + right) / 2;
    if(arr[mid] == x || arr[mid] == 0){
        if(mid < first){
            first = mid;
        }
        return search(arr, mid + 1, right, x, first);
    }
    return search(arr, left, mid - 1, x, first);
}

int sum(int* arr, int n, int x){
    if(n==0){
        return 0;
    }
    if(arr[n - 1] >= x){
        return arr[n-1] + sum(arr, n-1,x);
    }
    return sum(arr, n - 1, x);
}

int main(){
    int n, x;
    cin >> n >> x;
    if(n < 1 || n > 2000 || x < 1 || x > 1000 || cin.fail()){
        return 1;
    }
    int *arr = new int[n];
    for(int i = 0; i< n; i++){
        cin >> arr[i];
    }
    int countdigits = count(arr, 0, n - 1, x);
    int sumdigits = sum(arr, n, x);
    int first = n;
    int firstsearch = search(arr, 0, n-1, x, first);
    cout << countdigits << endl << endl << sumdigits << endl;
    delete[] arr;
    return 0;
}