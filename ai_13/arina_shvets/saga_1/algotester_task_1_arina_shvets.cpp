#include <iostream>
#include <cmath>
using namespace std;

// Критерій 16: структура для збереження координат коня.
struct Knight{
    char column;
    int row;
};

int main(){
    int n;
    cin >> n;

    // Критерій 7: двовимірний масив для збереження стану шахівниці.
    bool board[8][8] = {};

    for (int i = 0; i < n; i++){
        Knight k;
        cin >> k.column >> k.row;

        for (int r = 0; r < 8; r++){
            for (int c = 0; c < 8; c++){
                if (abs(r - (k.row - 1)) * abs(c - (k.column - 'a')) == 2){
                    board[r][c] = true;
                }
            }
        }
    }

    for (int r = 7; r >= 0; r--){
        for (int c = 0; c < 8; c++){
            cout << (board[r][c] ? 'K' : '.');
        }

        cout << endl;
    }

    return 0;
}