/*
Задача: Lab 5v1
Виконав: Сукач Андрій (ШІ-14)
*/
#include <iostream>

using namespace std;


int main(){
   unsigned long long a;
    int N;
    cin >> a >> N;

   int board[8][8];
for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
        board[r][c] = a % 2; // беремо молодший біт (0 або 1)
        a /= 2;              // відкидаємо його
    }
}

     int R, C;
     bool wasAlr[8][8] = {false};
for (int j = 0; j < N; j++) {
        cin >> R >> C;
    R--;
    C--;
 for (int r = 0; r < 8; r++) {
        board[r][C] = 1 - board[r][C];
}
for (int c = 0; c < 8; c++) {
    if(c != C){
    board[R][c] = 1 - board[R][c];
}
}
}
unsigned long long b = 0;
unsigned long long k = 1;

for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
        if (board[r][c] == 1) {
            b += k;
        }
        k *= 2; // наступний степінь двійки
    }
}
cout << b << endl;

return 0;
}
