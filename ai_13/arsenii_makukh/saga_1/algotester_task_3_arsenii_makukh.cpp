// Кумедні паролі

#include <iostream>
#include <string>

using namespace std;

void printPassword(const char* name, int left, int right) {
    if (left > right) {
        return;
    }

    cout << name[left];

    if (left != right) {
        cout << name[right];
    }

    printPassword(name, left + 1, right - 1);
}

int main() {
    string s;

    if (!(cin >> s) || s.length() > 10) {
        return 1;
    }

    const char* name = s.c_str();

    printPassword(name, 0, int(s.length()) - 1);

    cout << endl;

    return 0;
}