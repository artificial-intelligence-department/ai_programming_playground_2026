/*
Задача Algotester: Уставляти чи ні?
Зубак Тетяна
ШІ-12
*/
#include <cstdio>
#include <cstring>

char s[100001];

int main(){
    scanf("%s", s);
    int len = strlen(s), p = 1;
    while(p < len && s[p] == '0') p++;

    int e = len - p;
    if(e >= 2 || (e == 1 && s[p] >= '4')){
        for(int i = 0; i < p; i++) printf("%c", s[i]);
        printf("<<%s\n", s + p);
    } 
    else printf("%s\n", s);

    return 0;
}