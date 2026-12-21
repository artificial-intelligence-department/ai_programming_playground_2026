#include <iostream>
using namespace std;

int main(){
int n, B;
if(!(cin >> n >> B)) {
    cout << "Помилка, некоректний ввід.";
    return 1;
}
if(n<1 || n>100) {
    cout << "Помилка, некоректний ввід.";
    return 1;
}
if(B<1 || B>1000000) {
    cout << "Помилка, некоректний ввід.";
    return 1;
}

int a;
char nazv[n];
int arr[n] = {0};
for(int i =0; i<n; i++){
    cin >> nazv[i];
    int sum[B] = {0};
    for(int j =0; j<B; j++){
    cin >> sum[j];
    if(sum[j]<1 || sum[j]>1000000) {
    cout << "Помилка, некоректний ввід.";
    return 1;
    }
}
for(int j =0; j<B; j++){
    arr[i] += sum[j];
}

}
int temp;
for(int i =0; i<n; i++){
    for(int j =0; j<n; j++){
   if(arr[i]<arr[j]){
    temp = arr[i];
    arr[i]=arr[j];
    arr[j]=temp;
    swap(nazv[i], nazv[j]);
   }
}
}
for(int i =0; i<n; i++){
    cout << nazv[i] << " " << arr[i] << endl;
}
cout << arr[n-1]-arr[0] << endl;

return 0;
}