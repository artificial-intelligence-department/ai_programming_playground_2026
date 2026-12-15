#include <iostream>
using namespace std;
int Find(int *arr, const int n){
    int discount = arr[n];
    for(int i = n; i < n+3; i++){
        if(discount > arr[i]){
            discount = arr[i];
        }
        else if(discount > 10000){
            discount = 10000;
        }
    }
    return discount;
}
int main(){
    int n = 0;
    if(!(cin >> n) || n < 1 || n > 5000){
        return 0;
    }
    const int m = n;
    int arr[m];
    int suma = 0;
    int count = 0;
    int countdiscount = 0;
    for(int i = 0; i < n; i++){
        if(!(cin >> arr[i]) || arr[i] < 1 || arr[i] > 1000000){
            break;
        }
        count++;
        if(count == 3){
            countdiscount += Find(arr, i - 2);
            count = 0;
        }
        suma+=arr[i];
    }
    cout << (suma - countdiscount) << "\n";
    cout << countdiscount << "\n";
    return 0;
}