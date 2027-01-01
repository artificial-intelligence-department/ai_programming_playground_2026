#include <iostream>
using namespace std;

int main(){
int n, X;
cin >> n >> X;
if(n<1 || n>2000) {
    cout << "Помилка: некоректний ввід";
    return 1;
}
if(X<1 || X>1000) {
    cout << "Помилка: некоректний ввід";
    return 1;
}

int arr[n];
for(int i = 0; i < n; i++){
cin >> arr[i];
if(arr[i]<1 || arr[i]>1000) {
    cout << "Помилка: некоректний ввід";
    return 1;
}
}

for(int i = 0; i < n; i++){
    if(arr[i]<X) {
        cout << i << endl;
        break;
    }
    if(i == n-1) cout << n << endl;
}

for(int i = 0; i < n; i++){
if(X == arr[i]){
cout << i+1 << endl;
break;}
if(i == n-1) cout << 0 << endl;
}

int sum =0;
for(int i = 0; i < n; i++){
if(arr[i] >= X)
sum += arr[i];
}
cout << sum << endl;


return 0;
}
