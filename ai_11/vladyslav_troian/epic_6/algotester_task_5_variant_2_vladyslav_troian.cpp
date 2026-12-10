#include <iostream>
using namespace std;

void afterTheEarthquake(char **matrix, int rows, int cals)
{
    for (int i = rows-2; i >= 0; i--){
        for (int j = 0; j < cals; j++){
            if (matrix[i][j] == 'S'){
                for (int q = i+1; q < rows; q++){
                    if (matrix[q][j] == 'O'){
                        swap(matrix[q][j], matrix[q-1][j]);
                    } else if (matrix[q][j] == 'X' || matrix[q][j] == 'S'){
                        break;
                    }
                }
            }
        }
    }
}

int main()
{
    int H;
    int W;
    cin >> H >> W;
    char **matrix = new char*[H];
    for (int i = 0; i < H; i++){
        matrix[i] = new char[W];
    }

    for (int i = 0; i < H; i++){
        for (int j = 0; j < W; j++){
            cin >> matrix[i][j];
        }
    }

    afterTheEarthquake(matrix, H, W);
    for (int i = 0; i < H; i++){
        for (int j = 0; j < W; j++){
            cout << matrix[i][j];
        }
        cout << endl;
    }

    for (int i = 0; i < H; i++){
        delete[] matrix[i];
    }
    delete[] matrix;
    return 0;
}