#include <iostream>
using namespace std;
const int Max=1000;
int main(){
    int p, n;
    int x[Max];
    bool visited[Max];
    if(!(cin>>n>>p) || n<1 ||n>1000 || p<0 || p>1000000){
        return 1;
    }
    for(int i=0; i<n; i++){
        cin>>x[i];
        visited[i]=false;
    }
    int alldistance=0;
    for(int i=0; i<n; i++){
        int bestpoint=-1;
        int bestdist=0;
        for(int j=0; j<n; j++){
            if(visited[j]==true) continue;
            int dist=x[j]-p;
            if(dist<0) dist=-dist;
            if(bestpoint==-1 || dist<bestdist){
                bestpoint=j;
                bestdist=dist;
            }
        }
        visited[bestpoint]=true;
        alldistance+=bestdist;
        p=x[bestpoint];
        cout<<bestpoint+1<<" ";
    }
    cout<<endl<<alldistance<<endl;
    return 0;
}