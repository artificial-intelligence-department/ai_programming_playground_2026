#include <iostream>
#include <cstdio>

using namespace std;

int row(int &arr, int &freespace, int streak, int &rec){
    for(int i = 0; i < n; i++){
        if(arr[i] == "."){
            freespace++;
        }
    }
}

int main(){
    int n, m;
    cin >> n >> m;

    int freespace = 0;
    int streak = 0;
    int rec = 0;


    int arr[100][100];

    int** rows = new int*[n];
    int* cols = new int[m];


    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            cin >> arr[i][j];
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            cout << arr[i][j] << " ";
        }
    }

    return 0;
}