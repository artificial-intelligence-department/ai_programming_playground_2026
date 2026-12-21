#include <iostream>
#include <cstdio>
using namespace std;

void enterNum(int &a){
    while (!(cin >> a) || a < 0){
        cout << "Введіть число більше-рівне за 0\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

int main(){
    int n, m;
    enterNum(n);
    enterNum(m);
    char **matrix = new char*[n];
    for (int i = 0 ; i < n; i ++){
        matrix[i] = new char[m];
    }
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            cin >> matrix[i][j];
            if (matrix[i][j] != 'X' && matrix[i][j] != '.'){
                cout << "Неправильно введені дані!";
                return 1;
            }
        }
    }

    for ( int i = 0; i < n; i++){
        int counter_free = 0;
        int free_in_row = 0;
        int max = 0;
        for (int j = 0; j < m; j++){
            if (matrix[i][j] == '.'){
                counter_free++;
                free_in_row++;
            }
            if (max < free_in_row){
                max = free_in_row;
            }
            if (matrix[i][j] == 'X'){
                free_in_row = 0;
            }
        }
        prin<< counter_free<< " " << max<< endl;
    }

    double counter = 0;
        for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
                if (matrix[i][j] == 'X') counter++;
            }
        }
    
    }
    cout << (counter / (n*m)) << endl;



    for (int i = 0; i < n; i++){
        delete[] matrix[i];
    }
    delete[] matrix;
    return 0;
}