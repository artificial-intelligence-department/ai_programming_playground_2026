#include <iostream>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, x, y;
    cin >> N >> M;
    cin >> x >> y;

    int maxRow = x - 1;
    if (N - x > maxRow){ 
        maxRow = N - x;
    }

    int maxCol = y - 1;
    if (M - y > maxCol){
        maxCol = M - y;
    }

    int peak = maxRow + maxCol;

    for (int i = 1; i <= N; i++){
        for (int j = 1; j <= M; j++){
            int dx = i - x;
            int dy = j - y;
            if (dx < 0){
                dx = -dx;
            }
            if (dy < 0){
                dy = -dy;
            }

            if (j > 1){ 
                cout << ' ';
            }
            cout << peak - dx - dy;
        }
        cout << '\n';
    }
    return 0;
}