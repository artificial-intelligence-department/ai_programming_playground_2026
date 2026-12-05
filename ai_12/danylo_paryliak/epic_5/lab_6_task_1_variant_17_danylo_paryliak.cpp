#include <iostream>
#include <cstring>
#include <cstdio>
#include <cctype>

using namespace std;

int main(){

char s[256];

cout << "Введіть текст(в кінці поставте крапку)" << endl;

gets(s);

char* dot = strchr(s ,'.');
if(dot != nullptr){
    *dot = '\0';
}

char* words [128];
int count = 0;

char* token = strtok(s, " ");

while(token != nullptr){
    if(isalpha(token[0])){
        words[count] = token;
        count++;
    }
    token = strtok(nullptr, " ");
}

for(int i = 0; i < count; i++){
    for(int j = 0; j < count -i -1;j++){
        if(strcmp(words[j], words[j + 1]) > 0){
            char* temp = words[j];
            words[j] = words[j + 1];
            words[j + 1] = temp;
        }
    }
}

cout << "Відсортовані слова: ";
for(int i = 0; i < count; i++){
    cout<< words[i]<< " ";
} 
cout<<endl;

    return 0;
}

