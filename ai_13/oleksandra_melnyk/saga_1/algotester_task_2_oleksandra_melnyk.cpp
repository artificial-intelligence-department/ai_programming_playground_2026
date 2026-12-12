//симетрична матриця Мельник Олександра ШІ-13
#include <iostream>
using namespace std;
int main()
{
    int n, k=0;
    cin>>n;
    //вимога 7 - використано двовимірний масив (введення самої матриці)
    int f[n][n];
    for (int i=0; i<n; i++){
        for (int j=0; j<n; j++){
            char q;
            cin>>q;
            f[i][j]=q-'0';
        }
    }
    for (int i=0; i<n; i++){
        for (int j=0; j<n; j++){
            if (f[i][j]!=f[j][i]){
                k++;
            }
        }
    }
    if (k==0){
        cout<<"Yes"<<endl;
    }
    else{
        cout<<"No"<<endl;
    }
}

