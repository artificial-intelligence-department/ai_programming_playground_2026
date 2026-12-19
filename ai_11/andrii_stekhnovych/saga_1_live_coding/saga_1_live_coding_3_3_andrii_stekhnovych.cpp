#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

int main() {
    char s[1002];
    fgets(s, 1002, stdin);
    if(strlen(s)>0 && s[strlen(s)-1]=='\n') s[strlen(s)-1]='\0';
    int count  =0;
    for(char c:s) {
        if(c==',') {
            count++;
        }
    }
    char** words = new char* [count+1];
    for (int i=0; i<count+1; i++) {
        words[i]=new char[1001];
    }
    int curr_word=0;
    int curr_index=0;
    for (char c: s) {
        if(c==',') {
            curr_word++;
            curr_index=0;
        } else {
            if(curr_index == 0) {
                words[curr_word][curr_index] = toupper(c);
            } else {
                words[curr_word][curr_index] = tolower(c);
            }

            curr_index++;
        }
    }
    char* max = nullptr;
    int max_length=0;
    cout << count+1 << endl;
    for (int i =0; i< count+1; i++) {
        cout << i+1 << ". " << words[i]<< endl;
        if (strlen(words[i])>max_length) {
            max_length=strlen(words[i]);
            max = words[i];
        }
    }
    cout << max << endl;

}