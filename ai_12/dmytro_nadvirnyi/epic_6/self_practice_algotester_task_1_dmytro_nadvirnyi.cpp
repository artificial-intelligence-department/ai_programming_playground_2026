//гори акумів 2024

#include <iostream>
using namespace std;

struct Akum{int x;};
Akum a[100005];
int lifted[100005];

int main(){
    int n,p;
    cin>>n;

    for(int i=0;i<n;i++){
        cin>>a[i].x;
    }

    cin>>p;
    lifted[p]=1;
    int all=0;
    
    for(int i=0;i<n;i++){
        int x=a[i].x;
        if(lifted[x]==1||lifted[x+1]==1){
            all++;
            lifted[x]=1;
            lifted[x+1]=1;
        }
    }
    cout<<all;
    return 0;
}