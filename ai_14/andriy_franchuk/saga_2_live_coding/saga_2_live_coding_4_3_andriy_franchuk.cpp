#include<iostream>
#include<cstdio>
#include<cstring>

using namespace std;

char* press(char* text, char &max_letter, int &max){
    char* new_t = new char[2002];
    int ind = 0; 
    int counter = 1;
    char last = text[0];
    for(int i = 1; i < strlen(text);i++){
        if(last == text[i]){
            counter+=1;
        }else{
            if(counter > max){
                max = counter;
                max_letter = last;
            }
            new_t[ind] = last;
            bool h = 1;
            for(int i = 1000; i > 0; i/=10){
                if(counter/i%10 == 0 && h){
                    continue;
                }else{
                    h = 0;
                }
                new_t[ind+1] = '0' + counter/i%10;
                ind++;
            }
            ind++;
            counter = 1;
            last = text[i];
        }
    }
    new_t[ind] = last;
    bool h = 1;
    for(int i = 1000; i > 0; i/=10){
        if(counter/i%10 == 0 && h){
            continue;
        }else{
            h = 0;
        }
        new_t[ind+1] = '0' + counter/i%10;
        ind++;
    }
    return new_t;
}

int main(){
    char* text = new char[1500];
    scanf("%s", text);
    if(strlen(text) > 1000 || strlen(text) == 0){
        return 0;
    }
    int n = strlen(text);
    text[strlen(text)] = '\0';
    char max_letter = ' ';
    int max = 0;
    char* new_text = press(text, max_letter, max);
    printf("%s\n", new_text);
    printf("%c %d\n", max_letter, max);
    if(strlen(new_text)<strlen(text)){
        printf("YES\n");
    }else{
        printf("NO\n");
    }
    delete text;
    text = nullptr;
    delete new_text;
    new_text = nullptr;
}