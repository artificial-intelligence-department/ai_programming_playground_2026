// НЕКОРЕКТНИЙ ВИВІД

#include <iostream>
#include <stdio.h>
using namespace std;
int main(){
    int n;
    while (true){
        cin>>n;
        if (!cin.fail() && (n>=1)&&(n<=2000)) break;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    long long b;
    while (true){
        cin>>b;
        if (!cin.fail() && (b>=1) && (b<=2*1000000LL)) break;
         cin.clear();
        cin.ignore(10000, '\n');
    }
    int* p=new int[n];
    for (int i=0; i<n; i++){
        while(true){
             cin>>p[i];
            if (!cin.fail() && (p[i]>=1)&&(p[i]<=1000000)) break;
            cin.clear();
        cin.ignore(10000, '\n');
        }
    }
    int max=0;
    int count=0;
    for (int i=0; i<n; i++){
        if (p[0]+p[i]<=b){
            max=p[0]+p[i];
          if (p[i]!=p[0]) {
            count++;
          }

        }else if(p[0]+p[i]>b || (p[0]==p[i])){
        cout<<"NO"<<endl;
        }
    }
    cout<<max<<endl;
    cout<<count<<endl;
    delete[] p;
    return 0;
}
