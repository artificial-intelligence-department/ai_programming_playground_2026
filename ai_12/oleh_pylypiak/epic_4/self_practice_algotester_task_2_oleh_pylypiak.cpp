//2501
//Симетрична матриця
#include <iostream>
using namespace std;

int main(){
    int n;
    cin >> n;
    char a[n][n];
    for (int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            cin >> a[i][j];
        }
    }
    for (int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(a[i][j] != a[j][i]){
                cout << "No" << endl;
                return 0;
            }
        }
    }
    cout << "Yes" << endl;
    return 0;
}