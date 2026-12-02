/*
Снігурочка, Момоток Артем, ШІ-13
*/
#include <iostream>
#include <string>

using namespace std;

// Перевіряє, чи є рядок паліндромом
bool is_palindrome(string s) {
    int left = 0;
    int right = s.length() - 1;

    while (left < right) {
       
        char c1 = tolower(s[left]);
        char c2 = tolower(s[right]);

        if (c1 != c2) {
            return false;
        }
        left++;
        right--;
    }
    return true;
}

int main() {
    string word;
    int count = 0;

    while (cin >> word) {
        if (is_palindrome(word)) {
            count++;
        }
    }

    cout << count << endl;
    return 0;
}