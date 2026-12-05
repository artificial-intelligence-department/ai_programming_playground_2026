#include <iostream>
using namespace std;
int main(){
    int n,m,a[100][100],r[100]={0},c[100]={0},best=0; // двовимірний масив: таблиця n на m
    cin>>n>>m;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>a[i][j];
            r[i]+=a[i][j];
            c[j]+=a[i][j];
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            int cur=r[i]+c[j]-a[i][j];
            if(cur>best){best=cur;}
        }
    }
    cout<<best;
    return 0;
}
