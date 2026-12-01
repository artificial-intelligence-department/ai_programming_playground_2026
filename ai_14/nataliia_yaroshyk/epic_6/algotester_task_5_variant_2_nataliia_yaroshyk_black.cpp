#include <iostream>
#include <string>

using namespace std;

int main(){
    int N, M;
    cin >> N >> M;
    char m[N][M];

    for(int i = 0; i < N; i++){
        for(int j = 0; j < M; j++){
            cin >> m[i][j];
        }
    }

    for (int j = 0; j < M; j++){
        int empty_row = N - 1;
        for (int i = N - 1; i >= 0; i--){

            if(m[i][j] == 'X') {
                empty_row = i - 1;
            }else if(m[i][j] == 'S'){
                if(i != empty_row){
                    m[empty_row][j] = 'S';
                    m[i][j] = 'O';
                }

                empty_row--;
            }
        }
    }

    for(int i = 0; i < N; i++){
        for(int j = 0; j < M; j++){
            cout << m[i][j];
        }
        cout << '\n';
    }
    return 0;
}