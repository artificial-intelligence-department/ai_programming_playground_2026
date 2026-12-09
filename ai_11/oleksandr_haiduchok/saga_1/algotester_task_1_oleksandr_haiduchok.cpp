#include <iostream>
using namespace std;
long long Nsd(long long a, long long b){
    long long term;
    while(b != 0){
        term = a % b;
        a = b;
        b = term;
    }
    return a;
}
int main(){
    int n = 0;
    cin >> n;
    int arr[n];
    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }
    long long nsd = arr[0];
    for(int k = 1; k < n; k++){
        nsd = Nsd(nsd, arr[k]);
    }
    long long res = 0;
    for(int i = 0; i < n; i++){
        res += arr[i]/nsd;
    }
    cout << res;
    return 0;
}