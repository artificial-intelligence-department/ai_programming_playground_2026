#include <iostream>
using namespace std;
const int max_size=1000;
char cave[max_size][max_size+1];
int main(){
    int n,m;
    cin>>n>>m;
    for (int i=0; i<n; i++){
        cin>>cave[i];
    }
    for (int j=0; j<m; j++){
        int row=n-1;
        for (int i=n-1; i>=0; i--){
            if (cave[i][j]=='X'){
                row=i-1;
            }
            else if (cave[i][j]=='S'){
                cave[i][j]=cave[row][j];
                cave[row][j]='S';
                row--;
            }
        }
    }
    for (int i=0; i<n; i++){
        cout<<cave[i]<<endl;
    }
    return 0;
}