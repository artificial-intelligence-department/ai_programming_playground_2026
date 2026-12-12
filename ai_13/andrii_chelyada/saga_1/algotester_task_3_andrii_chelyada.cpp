// Дракон і кросворд, Челяда Андрій, ШІ-13

#include <iostream>

using namespace std;

//Вимога 13: використано параметри та аргументи функції - передаємо таблицю, її розміри і координати клітинки
bool isUni(char crossword[][100], int n, int m, int r, int c){
    bool found = false; // чи знайшли таку саму букву

    // перевіряємо рядок r
    for(int j = 0; j < m; j++){
        if(j == c){
            continue; //Вимога 11.1: використано continue - пропускаємо саму клітинку
        }
        if(crossword[r][j] == crossword[r][c]){
            found = true;
            break; //Вимога 11.2: використано break - повтор знайдено, далі шукати не треба
        }
    }

    // перевіряємо стовпець c
    for(int i = 0; i < n; i++){
        if(i == r){
            continue;
        }
        if(crossword[i][c] == crossword[r][c]){
            found = true;
            break;
        }
    }

    return !found;
}

int main(){
    //Вимога 7: використаний двовимірний масив - таблиця букв кросворду
    char crossword[100][100];
    int n, m;
    cin >> n >> m;

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            cin >> crossword[i][j];
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(isUni(crossword, n, m, i, j)){
                cout << crossword[i][j];
            }
        }
    }
    cout << endl;

    return 0;
}
