#include <cstdio>
#include <cstring>
#include <cctype>

int main(){
    char s[256];
    printf("Введіть текст (до 255 символів, крапка в кінці): ");
    if(fgets(s, sizeof(s), stdin) == nullptr){
        return 1;
    }
    s[strcspn(s, "\r\n")] = '\0';

    // прибираємо крапку в кінці
    int len = strlen(s);
    if(len > 0 && s[len - 1] == '.'){
        s[len - 1] = '\0';
    }

    // розбиваємо рядок на слова
    char *words[128];
    int count = 0;
    char *tok = strtok(s, " ");
    while(tok != nullptr && count < 128){
        words[count++] = tok;
        tok = strtok(nullptr, " ");
    }

    // збираємо індекси слів, що починаються з цифри
    int pos[128];
    int k = 0;
    for(int i = 0; i < count; i++){
        if(isdigit((unsigned char)words[i][0])){
            pos[k++] = i;
        }
    }

    // сортуємо ці слова за спаданням (вибором)
    for(int i = 0; i < k - 1; i++){
        int maxIdx = i;
        for(int j = i + 1; j < k; j++){
            if(strcmp(words[pos[j]], words[pos[maxIdx]]) > 0){
                maxIdx = j;
            }
        }
        char *tmp = words[pos[i]];
        words[pos[i]] = words[pos[maxIdx]];
        words[pos[maxIdx]] = tmp;
    }

    // вивід
    for(int i = 0; i < count; i++){
        if(i){
            printf(" ");
        }
        printf("%s", words[i]);
    }
    printf(".\n");
    return 0;
}