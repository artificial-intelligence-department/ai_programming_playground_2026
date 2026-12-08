/*  Lab 5 variant: 20
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
using namespace std;

void minznach(int **arr, int rows, int cols, int &minimal){
    int MIN=*(*arr);
    minimal=0;
    for(int i=0; i<rows; i++){
        int *row = arr[i];
        for(int j=0; j<cols; j++){
            if(MIN>*(row + j)){ 
                MIN=*(row + j);
            }
        }
    }
    minimal=MIN; 
}
void nePovtorka(int **arr, int rows, int cols, int &minimal){
    int MAX=9999999;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int chyslo = arr[i][j];
            int count = 0;
            for (int m = 0; m < rows; m++){
                for (int n = 0; n < cols; n++){
                    if (arr[m][n] == chyslo){
                        count++;
                    }
                }
            }
            if (count>1){
                for (int m = 0; m < rows; m++){
                    for (int n = 0; n < cols; n++){
                        if (arr[m][n] == chyslo){
                            arr[m][n]=MAX;
                        }
                    }
                }
            }
        }
    }
    minznach(arr, rows, cols, minimal);
    if(minimal == 9999999){
        cout << "Неповторюваних елементів у масиві нема" << endl;
    }
    else {cout << "Мінімальне значення у матриці: " << minimal << endl;}
}

int main(){
    int rows,cols;
    cout << "Кількість рядків: "<< endl;
    cin >> rows;
    cout << "Кількість стовпців: " << endl;
    cin >> cols;
    int **arr=new int *[rows];
    cout << "Введіть значення матриці: "<< endl;
    for(int i=0; i<rows; i++){
        arr[i]=new int [cols];
    }
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            cin >> arr [i][j];
        }
    }
    int minimal;
    nePovtorka(arr, rows, cols, minimal);
    for (int i=0; i<rows; i++) {
        delete[] arr[i];
        arr[i] = nullptr;
    }
    delete[] arr;
    arr = nullptr;
    return 0;
}