#include <iostream>
using namespace std;


void poshuknayb(int arr[][1000], int n, int m, int &maksymum){
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            if(maksymum < arr[i][j]) maksymum=arr[i][j];
        }
    }
}

void nulovimiscya(int arr[][1000], int n, int m, int &nuliki){
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            if(arr[i][j]==0) nuliki++;
        }
    }
}

int main(){
    int n, m;
    if(!(cin >> n) || n<1 || n>100){
        cout << " n має бути числом від 1 до 100" << endl;
        return 0;
    }
    if(!(cin >> m) || m<1 || m>100){
        cout << " m має бути числом від 1 до 100" << endl;
        return 0;
    }
    int **arr=new int *[m];
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){    
            cin >> arr[i][j];
        }
    }
    int maksymum=-1;
    int nuliki=0;

    cout << maksymum << endl;

    for(int i=0; i<n; i++){
        delete[] arr[i];
        arr[i]=nullptr;
    }
    delete arr;
    arr=nullptr;




    return 0;
}

/*if(!(cin >> arr[i][j]) || arr[i][j] > 1000 || arr[i][j] < 0){
                return 0;
            } */