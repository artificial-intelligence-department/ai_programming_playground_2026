#include <iostream>
#include <cstring>
#include <cctype>
#include <string>
using namespace std;

bool isPalindrom(const char* word) {
    int len = strlen(word);
    const char* left = word;
    const char* right = word + len - 1;
    bool ok = true;

    while (left < right) {
        if (tolower(*left) != tolower(*right)) {
            ok = false;
            break;  //11 в коді використано оператори break і continue -- для виходу з циклу якщо символи різні
        }
        left++;
        right--;
    }
    return ok;
}

int main(){
    char words[512][1024]; //7. в коді використаний двовимірний масив -- для зберігання 512 слів по 1024 символів
    int wordCount = 0;

    string line;
    while (getline(cin, line)) {
        char* copy = new char[line.length() + 1];  //17. в коді використано вказівники -- для зберігання адреси масиву під час динамічного виділення пам'яті
        strcpy(copy, line.c_str());

        char* token = strtok(copy, " ");
        while (token != nullptr) {
            if (strlen(token) == 0) {
                token = strtok(nullptr, " ");
                continue;   //11. в коді використано оператори break і continue -- для пропущення ітерації якщо фрагмент пустий
            }
            
            strcpy(words[wordCount], token);
            wordCount++;
            
            token = strtok(nullptr, " ");
        }
        
        delete[] copy;
    }

    int counter = 0;
    for (int i = 0; i < wordCount; i++) {
        if (isPalindrom(words[i])) {
            counter++;
        }
    }

    cout << counter << endl;
    return 0;
}