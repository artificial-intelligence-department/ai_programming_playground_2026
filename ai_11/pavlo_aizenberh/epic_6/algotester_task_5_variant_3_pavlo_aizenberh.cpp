#include <iostream>
#include <cmath>
using namespace std;

int main(){
    //map size
    int N, M;
    cin >> N >> M;
    //peak coords
    int x, y;
    cin >> x >> y;
    int farthestX;
    int farthestY;
    int** arr = new int*[N];

    for (int i = 0; i < N; i++){
        arr[i] = new int[M];
    }

    if (x - 1 > N - x) farthestX = 1;
    else farthestX = N;

    if (y - 1 > M - y) farthestY = 1;
    else farthestY = M;

    int xway = abs(farthestX - x);
    int yway = abs(farthestY - y);
    int peakval = xway + yway;
    
    for (int i = 0; i < N; i++){
        for (int j = 0; j < M; j++){
            int vertical = abs((i + 1) - x);
            int horizontal = abs((j + 1) - y);
            arr[i][j] = peakval - (vertical + horizontal);
        }
    }

    for(int i = 0; i < N; i++){
        for (int j = 0; j < M; j++){ 
            cout << arr[i][j] << " ";
        }
    cout << "\n";
    }

    for (int i = 0; i < N; i++) delete[] arr[i];
    delete[] arr;
}