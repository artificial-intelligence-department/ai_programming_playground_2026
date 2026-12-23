#include <iostream>
#include <cmath>
using namespace std;

int main(){


int n;

int pochatok;
cin>>n;
if (n <=0 || n>1000 ) {
    cout<<"Ви вели не валідне число спробуйте ще раз";
    return 0;
}
//
if (cin.fail()|| cin.peek () != '\n'){
    cout<<"Помилка ввдене не валідне значення";
    return 0 ;
}
cin>>pochatok;
if (pochatok  <0 || pochatok>1000000){
    cout<<"Ви вели не валідне число спробуйте ще раз";
    return 0;
}

if (cin.fail() || cin.peek () != '\n'){
    cout<<"Помилка ввдене не валідне значення";
    return 0 ;
}
int a[1000];
bool prov[1000];

for(int i = 0 ; i < n ; i ++){
    cin>>a[i];
      prov[i] = false;
if (a[i]  <0 ||a[i]>1000000){
    cout<<"Ви вели не валідне число спробуйте ще раз";
    return 0;
}
if (cin.fail()){
    cout<<"Помилка ввдене не валідне значення";
    return 0 ;
}}
long long sum  = 0 ;
for (int i = 0 ; i < n ; i++ ){
    int f = -1 ;
    for (int k = 0 ; k < n ; k++ ){
if (prov[k]){
    continue;
}
if(f ==-1 || abs (a [k] -pochatok) < abs ( a [ f] -pochatok )){
f = k;
}

    }
prov[f] = true;

sum+= abs (a[f]-pochatok);
pochatok = a[f];


cout<<f+1<<" ";
}
cout<<endl<<sum<<endl;
return 0 ;
}