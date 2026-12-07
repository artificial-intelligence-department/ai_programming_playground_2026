/*Saga 1 Al Task 5 Замовлення від квітникарів
Sofiia Chovhan AI-14 */
#include <iostream>
using namespace std;
int main(){
int n, m;
cin >> n >> m;
//використаний двовимірний масив 
int a[100][100];
//використаний одновимірний масив 
int row[100] = {};
int col[100] = {};
int max = 0;
for( int i = 0; i < n ; i ++){
    for(int k = 0; k < m ; k++){
        cin >> a[i][k];
    }
}
for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
        row[i] += a[i][j];
        col[j] += a[i][j];

    }
}
for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
        int sum = row[i] + col[j] - a[i][j];
        if(sum > max){
            max = sum;
        }
    }
}
cout << max << endl;
    return 0;
}