#include <iostream>
using namespace std;

int main(){
    int a, b, M, n;
    cin >> a >> b >> M >> n;
    if(a < 1 || a > M || b < 1 || b > M 
    || M > 1000 || n < 1 || n > 30){
        cout << "Помилка. Ви ввели некоректні значення";
        return 1;
    }
    int arr[n];
    arr[0] = a;
    arr[1] = b;
    for(int i = 2; i < n; i++){
        arr[i] = arr[i - 1] + arr[i - 2];
        if(arr[i] > M){
            arr[i] = M;
        }
    }
    cout << arr[n - 1] << endl;

    int total = 0;
    for(int i = 0; i < n; i++){
        total+=arr[i];
    }
    cout << total << endl;
   
    bool found = false;
    for(int i = 0; i < n; i++){
        if(arr[i] == M){
            found = true;
            cout << i + 1 << endl;
            break;
    }
    }
    if(found == false){
        cout << "0" << endl;
    }
    return 0;
}