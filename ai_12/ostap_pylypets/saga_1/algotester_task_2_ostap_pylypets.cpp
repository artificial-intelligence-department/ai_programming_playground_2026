//Дракон і кросворд
#include <iostream>
using namespace std;

// Умова 7: двовимірний масив — зберігає прямокутну таблицю кросворду розміром n x m символів
char grid[105][105];

int main(){
    int n = 0, m = 0;
    cin >> n >> m;

    for (int i = 0; i < n; i++){
        cin >> grid[i];
    }

    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            bool repeat = false;

            for (int c = 0; c < m; c++){
                if (c != j && grid[i][c] == grid[i][j]){
                    repeat = true;
                }
            }

            for (int r = 0; r < n; r++){
                if (r != i && grid[r][j] == grid[i][j]){
                    repeat = true;
                }
            }

            if (!repeat){
                cout << grid[i][j];
            }
        }
    }

    cout << endl;
    return 0;
}

