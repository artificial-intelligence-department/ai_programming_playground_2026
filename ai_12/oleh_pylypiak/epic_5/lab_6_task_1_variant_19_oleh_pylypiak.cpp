/*  Lab 6v19
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <cstdio>
#include <cstring>
#include <cctype>

bool identyfikator(const char *words){
    if(words==nullptr || words[0] == '\0') {
        return false;
    }
    if (!isalpha((unsigned char)words[0]) && words[0] != '_') {
        return false;
    }
    for (int i=1; words[i] != '\0'; ++i) {
        if (!isalnum((unsigned char)words[i]) && words[i] != '_') {
            return false;
        }
    }
    return true;
}

int main(){
    char text[256];
    char rechennya[256] = "";
    printf("Введіть текст (до 255 символів):\n");
    if (fgets(text, sizeof(text), stdin) != NULL) {
        if(strchr(text, '\n') == NULL){
            printf("Помилка: довжина тексту не повинна перевищувати 255 символів.\n");
            return 0;
        }
    text[strcspn(text, "\n")] = '\0';
    }
    char *words=strtok(text, " .");
    bool persheSlovo=true;
    while(words != nullptr){
        if(identyfikator(words)){
            if(!persheSlovo){
                strcat(rechennya, " ");
            }
            strcat(rechennya, words);
            persheSlovo=false;
        }
        words=strtok(nullptr, " .");
    }
    strcat(rechennya, ".");
    printf("Рядок після знищення не-ідентифікаторів: \n");
    printf("%s\n", rechennya);
    return 0;
}