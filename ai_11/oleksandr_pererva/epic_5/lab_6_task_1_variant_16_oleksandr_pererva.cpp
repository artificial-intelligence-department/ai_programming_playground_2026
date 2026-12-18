/*
Lab task 1
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

int main() {
    char text[256];
    if(!fgets(text, sizeof(text), stdin)){
        cout<<"Помилка"<<endl;
        return 1;
    }
    int text_length = strlen(text);
    while(text_length > 0 && (text[text_length - 1] == '\n' || text[text_length - 1] == '\r' || text[text_length - 1] == '.')){
        text[--text_length] = '\0';
    }
    char words[130][256];
    int n = 0;
    char* word = strtok(text, " ");
    while(word != nullptr) {
        strcpy(words[n++], word);
        word = strtok(nullptr, " ");
    }
    bool is = false;
    for(int i = 0; i < n; ++i) {
        int count = 0;
        for(int j = 0; j < n; ++j) {
            if(strcmp(words[i], words[j]) == 0) count++;
        }
        if(count == 1) {
            cout<<words[i]<<' ';
            is = true;
        }
    }
    if(!is) cout<<"Слів немає"<<endl;
}
