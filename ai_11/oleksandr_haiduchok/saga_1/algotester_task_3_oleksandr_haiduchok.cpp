#include <iostream>
using namespace std;
int main(){
    int n = 0;
    int m = 0;
    cin >> n >> m;
    int num[n][m];
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            cin >> num[i][j];
        }
    }
    int max = num[0][0];
    int maxmax[m];
    int indexj = 0;
    for(int i = 0; i < m; i++){
        for(int j = 0; j < n; j++){
            if(max < num[j][i]){
                max = num[j][i];
            }
        }
        maxmax[i] = max;
        max = 0;
    }
    int min = maxmax[0];
    for(int g = 0; g < m; g++){
        if(min > maxmax[g]){
            min = maxmax[g];
            indexj = g;
        }
    }
    int maxi = num[0][indexj];
    for(int h = 0; h < n; h++){
        if(maxi < num[h][indexj]){
            maxi = num[h][indexj];
        }
    }
    cout << maxi;
    return 0;
}
