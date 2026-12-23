#include <cstdio>

int main(){
    int n = 0;
    if(scanf("%d", &n) != 1 || n < 1 || n > 100)return 0;
    char trash = ' ';
    scanf("%c", &trash);
    char **arr = new char* [n];
    for(int i = 0; i<n; i++){
        arr[i] = new char[42];
        char buf[42];
        for(int j = 0; j<42; j++){
            scanf("%c", &buf[j]);
            if(buf[j] == '\n'){
                arr[i][j] = '\0';
                
            }
            arr[i][j] = buf[j];
        }
    }
    for(int i = 0; i<n; i++){
        printf("%s\n", arr[i]);
    }
    
    for(int i = 0; i<n; i++){
        delete[] arr[i];
    }
    delete[] arr;
    return 0;
}