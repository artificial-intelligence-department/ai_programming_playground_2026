#include<iostream>

using namespace std;

int main(){
    int n;
    int b;
    cin >> n >> b;
    int arr[n];
    for(int i = 0;i < n;i++){
        cin >> arr[i];
    }
    cout >> arr[n];

    return 0;
}