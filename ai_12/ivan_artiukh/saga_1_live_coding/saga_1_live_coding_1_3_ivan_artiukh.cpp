#include<cstdio>
using namespace std;

void rm(char **&fridge, int n){
    for(int i = 0; i < n; i++){
        delete[] fridge[i];
    }
    delete fridge;
    fridge = nullptr;
}

void analyse(char *p, int m, int &len, int &free){
    int curr_len = 0;
    if(m == 0){
        free = 0;
        len = 0;
        return;
    }
    for(int i = 0; i < m; i++){
        if(p[i] == '.'){
            curr_len ++;
            free ++;
        }
        else if(p[i] == 'X'){
            len = (curr_len > len)? curr_len : len;
            curr_len  = 0;
        }
    }
    len = (curr_len > len)? curr_len : len;
}

int main(){
    int n = 0;
    int m = 0;
    if(scanf("%d %d", &n , &m) != 2){
        printf("Incorect input\n");
        return 0;
    }
    char **fridge = new char*[n];
    for(int i = 0; i  < n; i ++){
        fridge[i] = new char[m];
        for(int j = 0; j < m; j++){
            char tmp;
            if(scanf(" %c", &tmp) != 1 || (tmp != '.' && tmp != 'X')){
                printf("Incorect input\n");
                rm(fridge, i);
                return 0;
            }
            fridge[i][j] = tmp;

        }
    }
    double sum = 0;
    int logest_streak = 0;
    int p = 1;
    for(int i = 0; i < n; i++){
        int len = 0;
        int free = 0;
        analyse(fridge[i], m, len, free);
        printf("%d %d\n", free, len);
        if(len > logest_streak){
            p = i + 1;
            logest_streak = len;
        }
        sum += free;

    }
    sum = (m*n - sum) /(m*n) * 100.0l;
    printf("%.2lf\n%d\n", sum, p);
    rm(fridge, n);
}