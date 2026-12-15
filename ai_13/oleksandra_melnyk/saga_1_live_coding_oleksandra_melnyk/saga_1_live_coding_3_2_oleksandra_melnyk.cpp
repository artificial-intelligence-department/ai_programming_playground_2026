#include <iostream>
using namespace std;
int gcb1(int a, int b){
    if (b==0){
        return a;
    }
    return gcb1(a,a%b);
}
int gcb2(int a[], int n){
    if (n==0)
    {
        return 0;
    }
    return gcb2(a+n,n);
}
int main()
{
    int n;
    cin>>n;
    if (n<1 || n>100){
        cout<<"Помилка! Кількість видів печива має бути в межах 1-100."<<endl;
        return 0;
    }
    long long f[n];
    for (long long i=0; i<n; i++){
        cin>>f[i];
        if (f[i]<0 || f[i]>1000000000){
            cout<<"Помилка. Кількість штук одного видума має бути в межах 0-1000000000"<<endl;
            return 0;
        }
    }
    for (long long i=0; i<n; i++){
        cout<<f[i]<<" ";
    }
    //новий масив який являє собоювсі елементи поділені на їх нсд і порахувати їх суму. 
    //вивести кількість елементів у новому масиві. з нового рядка сам масив і його суму.
}

