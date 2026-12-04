#include <iostream>
using namespace std;

void delArr(char** arr, int N) {
    for (int i = 0; i < N; ++i) {
        delete[] arr[i];
    }
    delete[] arr;
}

int main() {
    int N, M;
    cin >> N >> M;
    char** arr = new char*[N];
    for (int i = 0; i < N; ++i) {
        arr[i] = new char[M];
    }
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            cin >> arr[i][j];
            if (arr[i][j] != 'O' && arr[i][j] != 'S' && arr[i][j] != 'X') {
                cout << "Некоректний символ у матриці.\n";
                delArr(arr, N);
                return 1;
            }                                       
        }
    }
    for (int j = 0; j < M; ++j) {
        int bottom = N - 1;

        for (int i = N - 1; i >= 0; --i) {
            if (arr[i][j] == 'X') {
                bottom = i - 1;
            } 
            else if (arr[i][j] == 'S') {
                arr[i][j] = 'O';
                arr[bottom][j] = 'S';
                --bottom;
            }
        }
    }


    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            cout << arr[i][j];
        }
        cout << '\n';
    }
    delArr(arr, N);
    return 0;
}