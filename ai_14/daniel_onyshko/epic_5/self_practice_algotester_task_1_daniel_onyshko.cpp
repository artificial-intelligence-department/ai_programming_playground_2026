#include <cstdio>
#include <cstring>
 
int main(){
    char s[1024];
    if(fgets(s, sizeof(s), stdin) == nullptr){
        printf("0\n");
        return 0;
    }
    s[strcspn(s, "\r\n")] = '\0';
    int len = strlen(s);
    if(len == 0){
        printf("0\n");
        return 0;
    }
    int result = 1;
    for(int i = 1; i < len; i++){
        if(s[i] != s[i - 1]){
            result++;
        }
    }
    printf("%d\n", result);
    return 0;
}

