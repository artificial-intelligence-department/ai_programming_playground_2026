// algotester task 5 variant 2
#include <iostream>

using namespace std;

int main(){
    int N, M;
    cin >> N >> M;

    char **cave = new char*[N];
    for(int i = 0; i < N; i++){
        cave[i] = new char[M + 1];
        for(int j = 0; j < M; j++){
            cin >> cave[i][j];
        }
        cave[i][M] ='\0';
    }

    for(int j = 0; j < M; j++){
        int floor = N - 1;
        for(int i = N - 1; i >= 0; i--){
            if(cave[i][j] == 'X'){
                floor = i - 1;
            }
            else if(cave[i][j] == 'S'){
                cave[i][j] = 'O';
                cave[floor][j] = 'S';
                floor -= 1;
            }
        }
    }

    for(int i = 0; i < N; i++){
        cout << cave[i] << endl;
    }


    for(int i = 0; i < N; i++){
        delete[] cave[i];
    }
    delete[] cave;


    return 0;
}