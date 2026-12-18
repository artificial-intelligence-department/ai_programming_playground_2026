#include <cstdio>

int main(){
    int n, b;
    if(!scanf("%d %d", &n, &b)){
        printf("ERROR\n");
        return 1;
    };
    if(n < 0 || b < 0){
        printf("ERROR\n");
        return 1;
    }

    int *mas = new int[n];

    int sum = 0;
    int count = 0;
    int max = 0;

    for(int i = 0; i < n; i++){
        if(!scanf("%d", &mas[i])){
            printf("ERROR\n");
            return 1;
        }
        if(mas[i] < 0){
            printf("ERROR\n");
        }
    }

    for(int i = 0; i < n; i++){
        for(int j = i; j < n; j++){
            if(i == j){
                continue;
            }
            if((mas[i]+mas[j]) == b){
                count++;
                max = b;
            }
            else if((mas[i] + mas[j]) < b){
                if((mas[i] + mas[j]) > max){
                    max = mas[i] + mas[j];
                }
            }
        }
    }

    if(count == 0){
        printf("NO\n");
    }
    else{
        printf("%d\n%d\n", max, count);
    }

    delete[] mas;
    mas = nullptr;
    return 0;
}