/*
Algotester lab3 
Дохнюк Богдан 
ШІ-14
Варіант 3 
*/

#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;

    int n = s.length();
    int i = 0;

    while (i < n) {
        char c = s[i];
        int count = 0;

        while (i < n && s[i] == c) {
            count++;
            i++;
        }

        cout << c;
        if (count > 1) {
            cout << count;
        }
    }

    cout << endl;
    return 0;
}
