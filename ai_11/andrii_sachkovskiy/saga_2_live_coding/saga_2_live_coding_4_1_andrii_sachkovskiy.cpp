#include <iostream>
#include <cmath>
using namespace std;

int main(){

    int w;
    int n ; 

    cin>>hex >> n;
    cin >> dec >>w;


    if (w <=0 || w>1000 ) {
    cout<<"Ви вели не валідне число спробуйте ще раз";
    return 0;
}
// 
if (cin.fail()|| cin.peek () != '\n'){
    cout<<"Помилка ввдене не валідне значення";
    return 0 ;
}
int f = n / 65536 ;
int t = n % 65536;
int zon = abs(t-f )/1000 ;
int p = 0  ;

switch (zon){
case 0 :
p = 3000;
break;

case 1 :
p = 5000;
break;

case 2 :
p = 8000;
break;

case 3 :
p = 8000;
break;

default :
p = 12000;
}

p += w*200;

if ( t / 100000 == f/ 100000){
p += 1500;
}


cout << f << " "<<t<<endl;
cout << zon <<endl ;
cout<< p <<endl;
}