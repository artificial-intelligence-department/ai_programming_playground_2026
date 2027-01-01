#include <iostream>
#include <cstring>

using namespace std;

int max(int ** shelfs, int &a, int &b){
}

int main(){
    int n, m;

    scanf("%d%d", &n, &m);

    int ** shelfs = new int * [n];
    for (int i = 0; i < n; i++){
        shelfs[i] = new int[m];
    }

    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            scanf("%d", shelfs[i][j]);
        }
    }

    for (int i = 0; i < n; i++){
        int sum = 0;
        for (int j = 0; j < m; j++){
            sum = sum + shelfs[i][j]; 
        }

        printf("%d ", sum);
    }
    cout << "\n";


    for (int i = 0; i < n; i++){
        delete shelfs[i];
    }
    delete [] shelfs;


}