#include <iostream>

using namespace std;

int main(){
    const int max_n=1000;
    int n;
    if(!(cin>>n) || n < 1 || n>max_n){
        cout<<"Помилка вводу"<<endl;
        return 1;
    }
    // Критерій 7 - використано двовимірний масив для запису матриці
    char arr[max_n][max_n];
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            if(!(cin>>arr[i][j]) || (arr[i][j] !='0' && arr[i][j] != '1')){
                cout<<"Помилка вводу"<<endl;
                return 1;
             }
        }
    }
    bool sym = true;
    for(int i = 0; i < n; i++){
        // Критерій 11 - використано break і continue для перевірки на симетричність в циклі
        for(int j = 0; j < n; j++){
            if(arr[i][j]==arr[j][i]) continue;
            sym = false;
            break;
        }
        if(!sym) break;
    }
    if(sym) cout<<"Yes"<<endl;
    else cout<<"No"<<endl;
}