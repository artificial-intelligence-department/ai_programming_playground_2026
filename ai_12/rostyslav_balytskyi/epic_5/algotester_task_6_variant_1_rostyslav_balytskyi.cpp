#include <iostream>
#include <string>
#include <cctype>
#include <algorithm>

using namespace std;

string words[100005];

int main() {
    int n, k;
    if (!(cin >> n >> k)) {
        return 0;
    }

    for (int i = 0; i < n; i++) {
        cin >> words[i];
        for (int j = 0; j < words[i].length(); j++) {
        words[i][j] = tolower(words[i][j]);
        }
    }
    sort(words, words + n);

    bool letters[26] = {false}; // всі комірки масиву значення false

    int currentlettercount = 1;
    for (int i = 1; i <= n; i++) {
        if (i < n && words[i] == words[i - 1]) {
            currentlettercount++;
        } else {
            if (currentlettercount >= k) {
                string validWord = words[i - 1];
                for (int j = 0; j < validWord.length(); j++) { // перебирає кожну літеру слова
                    letters[validWord[j] - 'a'] = true; //віднімання ASCII-коду літери, щоб внести в масив
                }
            }
            currentlettercount = 1;
        }
    }

    int uniquelettercount = 0;
    for (int i = 0; i < 26; i++) {
        if (letters[i]) {
            uniquelettercount++;
        }
    }

    if (uniquelettercount == 0) {
        cout << "Empty!" << endl;
    } else {
        cout << uniquelettercount << endl;

        bool first = true;
        for (int i = 25; i >= 0; i--) { 
            if (letters[i]) {
                if (!first) {
                    cout << " ";
                }
                cout << (char)('a' + i); // виводимо літеру, додаючи її ASCII-код до 'a', вивід символу а не числа
                first = false;
            }
        }
        cout << endl;
    }
    
    return 0;
}