#include <iostream>
#include <cmath>

using namespace std;

int main(){
    int M, N;
    cin >> N >> M;


    int x, y;
    cin >> x >> y;
    x -= 1;
    y -= 1;

    int matrix[N][M];

    int min = 0;

    for(int i = 0; i < N; i++){
        for (int j = 0; j < M; j++){
            int height, hx, hy;
            hx = x - i;
            hy = y - j;
            matrix[i][j] = -(abs(hy) + abs(hx));
            if(matrix[i][j] < min){
                min = matrix[i][j];
            }
        }
    }


    for(int i = 0; i < N; i++){
        for(int j = 0; j < M; j++){
            cout << matrix[i][j] - min << " ";
        }
        cout << endl;
    }


}
