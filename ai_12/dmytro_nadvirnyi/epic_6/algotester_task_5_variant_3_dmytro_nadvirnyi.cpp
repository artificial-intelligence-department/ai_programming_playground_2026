#include<iostream>
#include<cstdlib>
using namespace std;

int N,M,x,y;
int vysota[1005][1005];
int main(){
ios::sync_with_stdio(false);

cin>>N>>M;
cin>>x>>y;

int H=(x-1>N-x?x-1:N-x)+(y-1>M-y?y-1:M-y);

for(int i=1;i<=N;i++){
        for(int j=1;j<=M;j++){   
            int dist=abs(i-x)+abs(j-y);
            vysota[i][j]=H-dist;
            cout<<vysota[i][j];

            if(j<M){
                cout<<" ";
            }
    }
    cout<<"\n";
}
return 0;
}