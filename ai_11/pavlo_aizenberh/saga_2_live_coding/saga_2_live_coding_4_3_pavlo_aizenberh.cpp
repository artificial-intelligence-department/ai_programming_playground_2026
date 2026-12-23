#include <cstdio>
#include <cstring>
using namespace std;

bool countChars(char* code, int len) {
    bool boolCode[1001] = {false};
    for (int i = 0; i < len; i++) {
        boolCode[(char)code[i]] = true;
    }

    int count = 0;
    for (int i = 0; i < 1001; i++) {
        if (boolCode[i]) count++;
    }

    bool isLonger = (count * 2) < len; 
    return isLonger;
        
}

void shortenString(char* code, int& len) {
    int count = 1;
    char longestLetter = code[0];
    char longestGroup = 1;
    for (int i = 1; i < len; i++) {

        //Крайній випадок (кінець)
        if (i == len - 1) {
            if (code[i - 1] == code[i]) {
                if (count + 1 > longestGroup) {
                    longestGroup = count;
                    longestLetter = code[i];
                }
                printf("%c%d", code[i], count + 1);
                break;
            }
            else {
                if (count > longestGroup) {
                    longestGroup = count;
                    longestLetter = code[i - 1];
                }
                printf("%c%d", code[i], count);
            break;
        }
        }
        //Крайній випадок (початок)
        if (i == 1) {
            if (code[i - 1] != code[i]) {
                printf("%c%d", code[i - 1], 1);
            }
        }

        //Продовжуємо послідовність
        if ((code[i - 1] == code [i]) && code[i] == code[i + 1]) {
            count++;
            continue;
        }
        //Зупиняєм послідовність
        else if ((code [i - 1] == code[i]) && code[i] != code[i + 1]) {
            printf("%c%d", code[i], count + 1);
            if (count > longestGroup) {
                longestGroup = count + 1;
                longestLetter = code[i];
            }
            
            count = 1;
        }
        //Одна буква
        else if (code[i] != code[i - 1] && code[i] != code[i + 1]){
            printf("%c%d", code[i], 1);
        }
    }

    printf("\n%c %d", longestLetter, longestGroup);
}

int main() {
    char* code = new char[1001];
    scanf("%s", code);
    int len = strlen(code);

    shortenString(code, len);

    bool isLonger = countChars(code, len);

    if (isLonger == true) printf("\nYES");
    else printf("\nNO");
    return 0;
}