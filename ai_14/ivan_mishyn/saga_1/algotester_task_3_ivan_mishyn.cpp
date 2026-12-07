#include <iostream>
using namespace std;

int main(){
    int n, m;
    if(!(cin >> n >> m) || n <= 0 || m <= 0 || n > 100 || m > 100){
        return 0;
    }

    // Критерій 7: двовимірний масив, таблиця кросворду
    char grid[100][100];
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(!(cin >> grid[i][j])){
                return 0;
            }
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            bool repeated = false;

            for(int col = 0; col < m; col++){
                if(col != j && grid[i][col] == grid[i][j]){
                    repeated = true;
                }
            }
            for(int row = 0; row < n; row++){
                if(row != i && grid[row][j] == grid[i][j]){
                    repeated = true;
                }
            }

            if(!repeated){
                cout << grid[i][j];
            }
        }
    }

    cout << "\n";
    return 0;
}
