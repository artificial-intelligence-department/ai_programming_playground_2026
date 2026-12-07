// Andrii Sachkovskyi AI-11 Algotester 0114
#include <iostream>
 using namespace std;
int main(){
int n ;
cin >>n ;
// вказівник p: виділяє динамічний масив на n координат котів
int *p = new int[n];

for (int i = 0 ; i < n ; i ++){
    cin>>p[i];
}

int max = p[0];
for (int i = 0 ; i < n; i ++){
if (max  < p[i]){
max = p[i];
}}
int min = p[0];
for (int i = 0 ; i < n; i ++){
if (min  > p  [i]){
min = p[i];
}}
int s = max - min ;
cout<<s;
delete[] p;
}