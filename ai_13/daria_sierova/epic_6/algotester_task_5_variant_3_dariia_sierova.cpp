#include <iostream>
using namespace std;

int main() {
    int N, M;
    cin >> N >> M; //розміри карти

    int x, y;
    cin >> x >> y; // координати
    if(x < 1 || x > N || y < 1 || y > M) return 0;

    x--;
    y--; // переводимо в індекси

    int** map = new int*[N];
    for(int i = 0; i < N; i++){
        map[i] = new int[M];
    }

    int peak = 0;
    for(int i = 0; i < N; i++){
        for(int j = 0; j < M; j++){
            int dist = abs(i - x) + abs(j - y); // шукаємо найдальшу відстань
            if (dist > peak) {
                peak = dist;
            }
        }
    }    
    //заповнюєм
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            int dist = abs(i - x) + abs(j - y);
            map[i][j] = peak - dist;
            cout << map[i][j] << " ";
        }
        cout << endl;
    }

    for(int i = 0; i < N; i++){
        delete[] map[i];
    }
    delete[] map;
    return 0;
}