#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

void del(char *arr){
    delete[] arr;
}

int main(){
    char *s = new char[1001], *res = new char[1001], bestL;
    int i = 0, bestS = 0, tempS = 1, j = 0;
    scanf("%s", s);
    char err;
    while(scanf("%c", &err) == 1 && err !='\n'){
        if(!isspace(err)){
            printf("Error\n");
            del(s);
            return 0;
        }
    }
    s[strlen(s)] = '\0';

    for(int i = 0; i <= (int)strlen(s); i++){
        if(s[i] != s[i + 1]){
            res[j++] = s[i];
            res[j++] = tempS + 48;
            tempS = 1;
        }
        else tempS++;
        if(bestS < tempS){
            bestS = tempS;
            bestL = s[i];
        }
    }
    if(bestL == 0){
        bestL = res[0];
        bestS = 1;
    }

    printf("%s\n%c %d\n%s\n", res, bestL, bestS, (strlen(s) > strlen(res) ? "YES" : "NO"));
    del(s);
    del(res);
    return 0;
}