#include <iostream>
using namespace std;
// двовимірний масив — для зберігання лотерейної таблиці nхm
    int lot[1000][1000];
int main() {
    int n, m;
   
    cin >> n >> m;
    int max[1000] = {};
    int best = 1001;
    for(int i = 0; i < n; i ++) {
        for(int j = 0; j < m; j++) {
          cin >> lot[i][j];  
    }
    }
    for(int i = 0; i < n; i ++) {
        for(int j = 0; j < m; j++) {
          if(lot[i][j] > max[j])
          max [j] = lot[i][j];
        }
    }
        for(int i = 0; i < m; i ++) {
        if (max[i] < best) best = max[i];
    }
    
    cout << best;
}