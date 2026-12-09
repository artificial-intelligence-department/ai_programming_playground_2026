#include <iostream>

using namespace std;
int main(){
    char arr[100][100] ={};
    int n;
    cin>>n;
    for (int i = 0; i<n; i++){
        for(int j =0; j<n; j++){
            cin>>arr[i][j];
        }
    }
    int total = 0;
    for (int i = 0; i<n; i++){
        for(int j =0; j<n; j++){
            if(arr[i][j]=='X'){
                int a = min(i+1, n-i);
                int b = min(j+1, n-j);
                total+=min(a,b);
            }
        }
    }
    cout<<total;
    return 0;
}