#include <cstdio>

using namespace std;

void findMax(int** a, int n, int m, int& max, int& bestr, int& bestc){
    max = a[0][0];
    bestr = 1;
    bestc = 1;
    for(int i = 0; i < n; i++){
       for(int j = 0; j < m; j++){
        if(a[i][j] > max){
            max = a[i][j];
            bestr = i + 1;
            bestc = j + 1;
        }
       }
    }
}

int main(){
    int n, m;
    scanf("%d %d", &n, &m);
    int** a = new int*[n];
    for(int i = 0; i < n; i++){
        a[i] = new int[m];
        for(int j = 0; j < m; j++) scanf("%d", &a[i][j]);
    }
    for (int i = 0; i < n; i++){
        int rSum = 0;
        for(int j = 0; j < m; j++) rSum += a[i][j];
        printf("%d", rSum);
        if(i < n -1) printf(" ");
    }
    printf("\n");
    int empty = 0;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++) if(a[i][j] == 0) empty++;
    }
    printf("%d\n", empty);
    int max, bestr, bestc;
    findMax(a, n, m, max, bestr, bestc);
    printf("%d %d\n", bestr, bestc);
    int full = 0;
    for(int j = 0; j < m; j++){
        int has_zero = 0;
        for(int i = 0; i < n; i++){
            if(a[i][j] == 0){
                has_zero = 1;
                break;
            }
        }
        if(!has_zero){
            full++;
        }
    }
    printf("%d\n", full);
    for(int i = 0; i < n; i++) delete[] a[i];
    delete[] a;
    return 0;
}