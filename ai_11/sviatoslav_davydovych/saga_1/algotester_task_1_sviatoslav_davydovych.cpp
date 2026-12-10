#include <iostream>
#include <string>

using namespace std;

// 12 - рекурсивна функція - для виведення рядка в маятниковому порядку
// 13 - параметри та аргументи
void print_pass(const string& s, int l, int r) {
    if (l > r) return;

    cout << s[l];
    if (l < r) {
        cout << s[r];
    }

    print_pass(s, l + 1, r - 1);
}

int main() {
    string s;
    cin >> s;

    print_pass(s, 0, (int)s.size() - 1);

    return 0;
}