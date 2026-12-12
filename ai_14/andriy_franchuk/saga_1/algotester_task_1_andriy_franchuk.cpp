#include <iostream>

using namespace std;

int findSector(int S[], int N){
    for(int k = 1; k < N; k++){
        bool find = 1;
        for(int i = 0; i < N; i++){
            for(int j = k; j < N; j+=k){
                if(i + j >= N){
                    break;
                }
                if(S[i] != S[i+j]){
                    find = 0;
                    break;
                }
            }
            if(!find){
                break;
            }
        }
        if(find){
            return k;
        }
    }
    return N-1;
}

int main() {
    // Критерій 4: в коді використана як мінімум одна цілочисельна константа - кількість елементів
    const int Max = 30000;

    int N;
    cin >> N;

    // Критерій 6: в коді використаний одновимірний масив - зберігає всі введені значення
    int S[Max];
    for(int i = 0; i < N; i++){
        cin >> S[i];
    }

    int sector = findSector(S, N);

    cout << sector << endl;
}