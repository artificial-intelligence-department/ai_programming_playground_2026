/*Algotester Task 5 Variant 1 
Автор:Сенько Вікторія
Група: ШІ-12 group3*/
#include <iostream>
using namespace std;
int main(){
    int N;
    unsigned long long a;
    cin>> a>> N;
    bool board[8][8];
    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            board[i][j]=(a>>(i*8+j))&1;
        }
    }
    for(int i=0; i<N; i++){
        int R, C;
        cin >> R >> C;
        R--;
        C--;
        for(int k=0; k<8; k++){
            board[R][k] = !board[R][k];
        }
        for(int m=0; m<8; m++){
            if(m != R) board[m][C] = !board[m][C];
        }
    }
    unsigned long long b=0;
    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            if(board[i][j]){
                b|=1ULL<<(i*8+j);
            }
        }
    }
    cout<<b<<endl;
    return 0;
}

