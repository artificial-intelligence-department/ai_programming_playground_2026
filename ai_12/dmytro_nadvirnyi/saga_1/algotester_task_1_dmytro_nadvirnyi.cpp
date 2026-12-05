#include <iostream>
using namespace std;
int main(){
    int n,a[100],ok=0;
    long long s=0,l=0;
    cin>>n;
    for(int i=0;i<n;i++){cin>>a[i];s+=a[i];} // одновимірний масив: зберігаємо n чисел
    for(int i=0;i<n-1;i++){
        l+=a[i];
        if(l==s-l){ok=1;}
    }
    if(ok==1){cout<<"TAK";} else {cout<<"NI";}
    return 0;
}
