#include <iostream>
using namespace std;

/*
 * Задача: Algotester Lab5v3
 * Щербак Орислав
 * Група ШІ-11
 */

int main(){
    int n, m, x, y;
    cin >> n >> m;
    cin >> x >> y;
    x--;
    y--;
    int **arr = new int*[n];
    for(int i = 0; i < n; i++){
        arr[i] = new int[m];
        for(int j = 0; j < m; j++){
            arr[i][j] = 0;
        }
    }
    for(int i = x - 1; i >= 0; i--){
        arr[i][y] = arr[i+1][y] - 1;
    }
    for(int i = x + 1; i < n;i++){
        arr[i][y] = arr[i-1][y] - 1;
    }
    for(int i = 0; i < n; i++){
        for(int j = y - 1; j >= 0; j--){
            arr[i][j] = arr[i][j + 1] - 1;
        }

        for(int j = y + 1; j < m; j++){
            arr[i][j] = arr[i][j - 1] - 1;
        }
    }
    int min = 0;
    for(int i = 0; i< n; i++){
        for(int j = 0; j < m; j++){
            if(arr[i][j]<min){
                min = arr[i][j];
            }
        }
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            cout << arr[i][j] - min << " ";
        }
        cout << endl;
    }
    for(int i = 0; i < n; i++){
        delete[] arr[i];
    }
    delete[] arr;
    return 0;
}