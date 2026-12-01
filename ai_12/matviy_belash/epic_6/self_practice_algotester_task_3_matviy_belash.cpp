/*
Белаш Матвій ШІ-12
Завдання з алготестеру "Зеник і задачі"
*/
#include <iostream>
using namespace std;

int main(){

    int n = 0; 
    cin >> n;
    int a[n];
    for(int i =0; i < n; i ++){
        cin >> a[i];
    }
    int m = 1;
    for(int i = 1; i < n; i ++){
        if(a[i-1] != a[i]) m ++;
    }
    cout << m;



    return 0;

}