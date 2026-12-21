#include <iostream>
using namespace std;

int main(){
int n, B;
if(!(cin >> n >> B)) {
    cout << "Помилка, некоректний ввід.";
    return 1;
}
if(n<1 || n>2000) {
    cout << "Помилка, некоректний ввід.";
    return 1;
}
if(B<1 || B>2000000) {
    cout << "Помилка, некоректний ввід.";
    return 1;
}



int arr[n];
for(int i =0; i<n; i++){
    if(!(cin >> arr[i])) {
    cout << "Помилка, некоректний ввід.";
    return 1;
    }
    if(arr[i]<1 || arr[i]>1000000) {
    cout << "Помилка, некоректний ввід.";
    return 1;
    }
}

int max = 0;
for(int i = 0; i<n; i++){
    for( int j =0; j<n; j++){
        if(i != j && arr[i]+arr[j]>max && arr[i]+arr[j]<=B){
            max = arr[i]+arr[j];
        }
    }
}
int count = 0;
for(int i = 0; i<n; i++){
    for( int j =0; j<n; j++){
        if(i != j && arr[i]+arr[j]==max){
            count++;
        }
    }
}

if(max>0) cout << max << endl << count/2 << endl;
else cout << "NO" << endl;
return 0;
}