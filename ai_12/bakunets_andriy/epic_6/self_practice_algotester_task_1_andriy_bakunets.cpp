#include <iostream>
#include <string>

using namespace std;

char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        c = c - 'A' + 'a'; // переводимо велику літеру в малу
    }
    return c;
}

bool isPalindrome(const string& word) {
    int left = 0;
    int right = word.length() - 1;

    while (left < right) {
        if (toLowerChar(word[left]) != toLowerChar(word[right])) {
            return false; // літери не збігаються, отже не паліндром
        }
        left++;
        right--;
    }
    return true;
}

int main() {

    string word;
    int count = 0;

    while (cin >> word) { // зчитуємо слова до кінця вводу (пробіли та рядки пропускаються)
        if (isPalindrome(word)) {
            count++;
        }
    }

    cout << count << endl;

    return 0;
}