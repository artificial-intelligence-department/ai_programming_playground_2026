#include <cstdio>

int main(){
    int n, b;
    if(!scanf("%d %d", &n, &b)){
        printf("ERROR\n");
        return 1;
    }
    if(n < 0 || b < 0){
        printf("Error. Invalid value.\n");
        return 1;
    }

    char mas[30];

    int i=0;
    while(n != 0){
        if(n%b < 10){
            mas[i] = '0' + n%b;
            n = n/b;
        }
        else{
            mas[i] = 'A' + (n%b)%10;
            n = n/b;
        }
        i++;
    }

    if(i == 0){
        printf("0\n");
    }
    else{
        for(int j = i-1; j >= 0; j--){
                printf("%c", mas[j]);
        }
    }
    printf("\n%d\n", i);
    bool isPal = true;
    for(int j = 0; j < i; j++){
        if(mas[j] != mas[i-j-1]){
            isPal = false;
        }
    }
    if(isPal){
        printf("YES\n");
    }
    else{
        printf("NO\n");
    }

    return 0;
}