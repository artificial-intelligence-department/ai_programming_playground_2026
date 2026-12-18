#include <iostream>

using namespace std;

int comb(int* arr, int len, int s, int sum = 0, int cur=0, int &ans){
    if (cur>=len) return;
    if (sum == s) ans++;
    comb(arr, len, s, sum, cur+1);
    comb(arr, len, s, sum + arr[cur], cur+1);
}

void sort(int *arr, int n){
    for (int i = 0; i<n; i++){
        for (int j = i; j<n; j++){
            if (arr[i]>arr[j]){
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int main(){
    int n, s;
    cin >> n >> s;
    
    int arr[n];

    for (int i = 0; i<n; i++){
        cin >> arr[i];
    }

    int ans = 0;
    sort(arr, n);
    comb(arr, n, s, 0, 0, ans);

    cout << ans;

    return 0;
}