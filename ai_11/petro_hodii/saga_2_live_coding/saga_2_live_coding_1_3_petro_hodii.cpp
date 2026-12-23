#include <cstdio>

using namespace std;

void calcPos(int &col, int &row, int** mas, int n, int m){
    int max = mas[0][0];
    col =0;
    row = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            if(mas[i][j] > max){
                col = i;
                row = j;
                max = mas[i][j];
            }
        }
    }
}

int main(){
    int n,m;
    if(!scanf("%d", &n)){return 1;}
    if(!scanf("%d", &m)){return 1;}

    int** mas = new int*[n];
    for(int i = 0; i < n; i++){
        mas[i] = new int[m];
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            scanf("%d", &mas[i][j]);
        }
    }

    int empty = 0;
    for(int i = 0; i < n; i++){
        int sum = 0;
        for(int j = 0; j < m; j++){
            sum += mas[i][j];
            if(mas[i][j] == 0){
                empty++;
            }
        }
        printf("%d ", sum);
    }
    printf("\n%d\n", empty);
    
    int col, row;
    calcPos(col,row, mas, n ,m);
    printf("%d %d\n", col+1, row+1);

    int res = m;
    for(int i = 0; i < m; i++){
        bool hasZero = false;
        for(int j = 0; j < n; j++){
            if(mas[j][i] == 0){
                hasZero = true;
                break;
            }
        }
        if(hasZero){
            res--;
        }
    }
    printf("%d\n", res);

    for(int i = 0; i < n; i++){
        delete[] mas[i];
    }
    delete[] mas;
    return 0;
}