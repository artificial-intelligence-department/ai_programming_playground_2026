/*
Lab 5 task 1
Перерва Олександр
ШІ-11
*/
#include <iostream>

using namespace std;

void checkRows(int** &arr, int rows, int cols){
    for(int i = 0; i < rows; i++){
        bool isNeg = false;
        for(int j = 0; j < cols; j++){
            if(arr[i][j]<0){
                isNeg = true;
                break;
            }
        }
        if(isNeg){
            int** newArr = new int*[rows];
            for(int k = 0; k < rows; k++){
                newArr[k] = new int[cols];
            }
            for(int k = 0; k < rows - 1; k++){
                for(int l = 0; l < cols; l++){
                    newArr[k][l] = arr[k][l];
                }
            }
            for(int k = i--; k < rows - 1; k++){
                for(int l = 0; l < cols; l++){
                    newArr[k][l] = arr[k + 1][l];
                }
            }
            for(int k = 0; k < cols; k++){
                newArr[rows - 1][k] = 0;
            }
            for(int k = 0; k < rows; k++){
                delete[] arr[k];
            }
            delete[] arr;
            arr = newArr;
        }
    }
    
}

int main(){
    int rows, cols;
    cout<<"Введіть кількість рядків: "; 
    if(!(cin >> rows) || rows < 1){
        cout << "Помилка вводу" << endl;
        return 1;
    }
    cout<<"Введіть кількість стовпців: "; 
    if(!(cin >> cols) || cols < 1){
        cout << "Помилка вводу" << endl;
        return 1;
    }
    cout<<"Введіть елементи двовимірного масиву "<<rows<<" x "<<cols<<":"<<endl;
    int** arr = new int*[rows];
    for(int i = 0; i < rows; i++){
        arr[i] = new int[cols];
    }
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            if(!(cin >> arr[i][j])){
            cout << "Помилка вводу" << endl;
            for(int i = 0; i < rows; i++){
                delete[] arr[i];
            }
            delete[] arr;
            return 1;
            }
        }
    }
    checkRows(arr, rows, cols);
    cout << "Новий масив елементів: "<<endl;
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            cout<<arr[i][j]<< " ";
        }
        cout<<endl;
    }
    for(int i = 0; i < rows; i++){
        delete[] arr[i];
    }
    delete[] arr;
    arr = nullptr;
}