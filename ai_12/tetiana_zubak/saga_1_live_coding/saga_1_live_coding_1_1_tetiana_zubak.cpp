#include <cstdio>
#include <cctype>

using namespace std;

const int size2 = 4;

enum Class{NoGl = 1, NoLac = 2, Veg = 4, Org = 8};

int main(){
    int m, f, m2[size2];
    char err;
    if(scanf("%d %d", &m, &f ) != 2 || !(m >= 0) || !(f <= 15)){
        printf("Error.\n");
        return 1;
    }
    while(scanf("%c", &err) == 1 && err != '\n'){
        if(!isspace(err)){
            printf("Error.\n");
            return 1;
        }
    }

    int k = 0;
    for(int i = 0; i < size2; i++){
        if(((m >> i) & 1) & ((f >> i) & 1) == 1) k++;
    }

    for(int i = size2 - 1; i >= 0; i--){
        printf("%d", (m >> i) & 1);
    }
    printf("\n%d\n%s", k, k > 0 ? "YES\n" : "NO\n");
    for(int i = size2 - 1; i >= 0; i--){
        printf("%d", ~((m >> i) & 1) & ((f >> i) & 1) & 1);
    }
    printf("\n");
    return 0;
}