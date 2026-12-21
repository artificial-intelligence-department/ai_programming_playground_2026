#include <iostream>

using namespace std;

int NSD( int a[1000], int n){
    for(int i = 0; a[i] < n; i++){
        
    }
}

int main(){
    int n;
    cout << "Введіть кількість видів печива: " << endl;
    cin >> n;
    if(cin.fail() || n < 1 || n > 100){
        cout << "Помилка вводу." << endl;
        return 1;
    }
    int cookies[1000];
    for(int i = 0; i < n; i++){
        cin >> cookies[i];
    }



    return 0;
}