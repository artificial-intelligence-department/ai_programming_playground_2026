#include <iostream>
using namespace std;
long long nsd(long long a,long long b){ // рекурсивна функція Шукає НСД
    if(b==0){return a;}
    return nsd(b,a%b);
}
long long nsk(long long a,long long b){
    return a/nsd(a,b)*b;
}
int main(){
    long long a,b,c;
    cin>>a>>b>>c;
    cout<<nsk(nsk(a,b),c);
    return 0;
}
