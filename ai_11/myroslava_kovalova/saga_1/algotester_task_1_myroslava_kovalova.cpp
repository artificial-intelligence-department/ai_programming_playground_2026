#include <iostream>
using namespace std;
int main(){
    int n,m,k;
    cin>>n>>m>>k;
    if(n>=m) cout<<"0";
    else if(k==1) cout<<"-1";
    else{
    int i = 0;
    long int new_height =n;
    for (; new_height<m; i++){
        new_height*=k;
    }
    cout<<i;
    }
}