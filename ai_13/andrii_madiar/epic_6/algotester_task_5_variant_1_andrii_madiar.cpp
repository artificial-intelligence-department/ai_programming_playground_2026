#include <iostream>
using namespace std;
int main(){
    unsigned long long a = 0;
    int n = 0;
    cin >> a >> n;
    bool trello[8][8];
    for(int row = 0; row<8; row++){
        for(int col = 0; col<8; col++){
            trello[row][col] = (a % 2 == 1);
            a /= 2;
        }
    }
    for(int i = 0; i<n; i++){
        int r = 0, c = 0;
        cin >> r >> c;
        r--;
        c--;
        for(int j = 0; j<8; j++){
            trello[r][j] = !trello[r][j];
        }
        for(int j = 0; j<8; j++){
            trello[j][c] = !trello[j][c];
        }
        trello[r][c] = !trello[r][c];
    }
    unsigned long long b = 0, pow = 1;
    for(int row = 0; row<8; row++){
        for(int col = 0; col<8; col++){
            if(trello[row][col])b += pow;
            pow *= 2;
        }
    }
    cout << b;
    return 0;
}