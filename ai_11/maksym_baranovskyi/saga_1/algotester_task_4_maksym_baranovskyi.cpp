#include <iostream>
using namespace std;

const int MAX = 100;

int main(){
    int n, m;
    cin >> n >> m;

    // вимога 7: двовимірний масив
    char city[MAX][MAX + 1];
    for(int i = 0; i < n; i++){
        cin >> city[i];
    }

    bool everyRow = true;
    for(int i = 0; i < n; i++){
        bool hasVirus = false;
        for(int j = 0; j < m; j++){
            if(city[i][j] == '1'){
                hasVirus = true;
            }
        }
        if(!hasVirus){
            everyRow = false;
        }
    }

    bool everyCol = true;
    for(int j = 0; j < m; j++){
        bool hasVirus = false;
        for(int i = 0; i < n; i++){
            if(city[i][j] == '1'){
                hasVirus = true;
            }
        }
        if(!hasVirus){
            everyCol = false;
        }
    }

    if(everyRow || everyCol){
        cout << "YES";
    }
    else{
        cout << "NO";
    }
    return 0;
}
