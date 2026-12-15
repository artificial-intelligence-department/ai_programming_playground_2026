#include <cstdio>

using namespace std;

int main(){
    int n, s;
    if(scanf("%d %d", &n, &s ) != 2 || !(n >= 0 & n <= 20) || !(s <= 200 && s >=0)){
        printf("Error.\n");
        return 1;
    }
    while(scanf("%c", &err) == 1 && err != '\n'){
        if(!isspace(err)){
            printf("Error.\n");
            return 1;
        }
    }

    int p[n];
    for(int i = 0; i < n; i++){
        if(scanf(" %d", &p[i]) != 1 || !(p[i] >= 1 & p[i] <= 500)){
        printf("Error.\n");
        return 1;
    }
    }
    while(scanf("%c", &err) == 1 && err != '\n'){
        if(!isspace(err)){
            printf("Error.\n");
            return 1;
        }
    }



    return 0;
}

//