#include <iostream>
using namespace std;
long long findNSD(long long NSD, long long num){
    while(NSD != 0){
        long long temp = NSD;
        NSD = num % NSD;
        num = temp;
    }
    return num;
}
int main(){
    int n;
    cin >> n;
    long long *arr = new long long [n];
    for(int i = 0; i<n; i++){
        cin >> arr[i];
    }
    long long nsd = arr[0];
    for(int i = 1; i<n; i++){
        nsd = findNSD(nsd, arr[i]);
    }
    long long sum = 0;
    for(int i = 0; i<n; i++){
        sum += (arr[i] / nsd);
    }
    cout << sum;
    delete[] arr;
    return 0;
}