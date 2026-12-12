#include <iostream>
using namespace std;
int main(){
    int n, m;
    cin >> n >> m;
    //критерій 7 двовимірний масив щоб зберігати дані
    char **arr = new char* [n];
    bool **contains = new bool* [n];
    for(int i = 0; i<n; i++){
        arr[i] = new char[m];
        contains[i] = new bool[m];
        for(int j = 0; j<m; j++){
            cin >> arr[i][j];
            contains[i][j] = false;
        }
    }
    for(int i = 0; i<n; i++){
        for(int j = 0; j<m; j++){
            for(int c = 0; c<m; c++){
                if(c != j &&arr[i][c] == arr[i][j]){
                    contains[i][j] = true;
                    //критерій 11 break щоб не перевіряти вже не потрібне і пройти по часу
                    break;
                }
            }
            if(!contains[i][j]){
                for(int r = 0; r<n; r++){
                    if(r != i && arr[r][j] == arr[i][j]){
                        contains[i][j] = true;
                        break;
                    }
                }
            }
        }
    }
    for(int i = 0; i<n; i++){
        for(int j = 0; j<m; j++){
            if(!contains[i][j])cout << arr[i][j];
        }
    }
    for(int i = 0; i<n; i++){
        delete[] arr[i];
        delete[] contains[i];
    }
    delete[] arr;
    delete[] contains;
}