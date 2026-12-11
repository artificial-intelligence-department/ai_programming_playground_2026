// Algotester Lab 6v1. Сергій Юрченко, ШІ-13.
#include <cctype>
#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;
int main() {
    size_t n, threshold;
    if (!(cin >> n >> threshold)) return 0;
    if (threshold == 0) threshold = 1;

    unordered_map<string, size_t> frequency;
    bool included[26] = {};
    for (size_t i = 0; i < n; ++i) {
        string word;
        cin >> word;
        for (char &c : word) {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
        if (++frequency[word] == threshold) { // Позначаємо літери при першому досягненні порога.
            for (char c : word) {
                if (c >= 'a' && c <= 'z') included[c - 'a'] = true;
            }
        }
    }

    int count = 0;
    for (bool present : included) {
        if (present) ++count;
    }
    if (count == 0) {
        cout << "Empty!\n";
        return 0;
    }
    // Прапорці дають вивід від z до a без сортування.
    cout << count << '\n';
    for (int i = 25; i >= 0; --i) {
        if (included[i]) {
            cout << static_cast<char>('a' + i);
            if (--count > 0) cout << ' ';
        }
    }
    cout << '\n';
}
