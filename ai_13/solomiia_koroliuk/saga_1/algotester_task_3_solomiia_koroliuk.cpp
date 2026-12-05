#include <iostream>

using namespace std;

// Двовимірний масив — квадратна матриця символів '0' та '1' розміру n x n
char grid[1005][1005];

int main(){

    int n = 0;
    cin >> n;
    for (int i = 0; i < n; i++){
        cin >> grid[i];
    }

    bool symmetric = true;
    for (int i = 0; i < n && symmetric; i++){
        for (int j = i + 1; j < n; j++){
            if (grid[i][j] != grid[j][i]){
                symmetric = false;
            }
        }
    }

    if (symmetric){
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    return 0;
}