// Ігор та дартс
#include <iostream>
using namespace std;

void score(char **target, int size, int c) // використав вказівники на адресу, щоб передати двохвимірний масив
{
    int score = 0;
    int value = 0;
    int i = 0;
    int j = 0;
    int edge = 0;
    while (c != 0){
        value++;
        for (; i < size; i++){
            if (target[i][j] == 'X'){
                score += value;
                target[i][j] = '.';
            }
        }
        i--;
        for (; j < size; j++){
            if (target[i][j] == 'X'){
                score += value;
                target[i][j] = '.';
            }
        }
        j--;
        for (; i >= edge; i--){
            if (target[i][j] == 'X'){
                score += value;
                target[i][j] = '.';
            }
        }
        i++;
        for (; j >= edge; j--){
            if (target[i][j] == 'X'){
                score += value;
                target[i][j] = '.';
            }
        }
        j++;
        i++;
        j++;
        edge++;
        size--;
        c--;
    }
    cout << score << endl;
}

int main()
{
    int size;
    cin >> size;
    // створив динамічний двохвимірний масив для запису даних
    char **target = new char*[size];
    for (int i = 0; i < size; i++){
        target[i] = new char[size];
    }

    for (int i = 0; i < size; i++){
        for (int j = 0; j < size; j++){
            cin >> target[i][j];
        }
    }
    int c;
    if (size % 2 != 0){
        c = size/2 +1;
    } else {
        c = size/2;
    }

    score(target, size, c);
    
    for (int i = 0; i < size; i++){
        delete[] target[i];
    }
    delete[] target;
}