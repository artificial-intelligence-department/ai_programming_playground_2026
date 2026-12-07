#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

const int Max = 100001; // виконаний критерій 4: цілочисельна константа, розмір буфера для слова

bool isPal(const char* s, int l, int r){ // виконаний критерій 13: параметри функції, s — слово, l і r — межі перевірки
    if(l >= r){
        return true;
    }
    if(tolower(s[l]) != tolower(s[r])){
        return false;
    }
    return isPal(s, l + 1, r - 1); // виконаний критерій 12: рекурсивна функція, перевіряє внутрішню частину слова
}

int main(){
    char s[Max]; // виконаний критерій 6: одновимірний масив символів
    int grade = 0;
    while(cin >> s){ // виконаний критерій 9: while, читає слова, поки є вхідні дані
        int n = strlen(s);
        if(isPal(s, 0, n - 1)){
            grade++;
        }
    }
    cout << grade;
    return 0;
}