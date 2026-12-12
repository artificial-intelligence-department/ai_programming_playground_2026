#include <iostream>
#include <string>
using namespace std;

int main(){
    //Вимога 1: використана цілочисельна змінна (int)
    int n, m;
    cin >> n >> m;

    //Вимога 7: використаний двовимірний масив
    int** city = new int*[n];

    for(int i = 0; i < n; i++) {
        city[i] = new int[m];
    }

    for(int i = 0; i < n; i++) {
        string row;
        cin >> row;

        for(int j = 0; j < m; j++) {
            city[i][j] = row[j] - '0';
        }
    }

    bool rows = true;
    bool cols = true;

    for(int i = 0; i < n; i++){
        bool found = false;

        for(int j = 0; j < m; j++){
            if(city[i][j] == 1){
                found = true;
                break;
            }
        }

        if(found == false){
            rows = false;
        }
    }

    for(int j = 0; j < m; j++){
        bool found = false;

        for(int i = 0; i < n; i++){
            if(city[i][j] == 1){
                found = true;
                break;
            }
        }

        if(found == false){
            cols = false;
        }
    }

    if(cols == false && rows == false){
        cout << "NO\n";
    } else {
        cout << "YES\n";
    }

    for(int i = 0; i < n; i++){
        delete[] city[i];
    }

    delete[] city;

    return 0;
}