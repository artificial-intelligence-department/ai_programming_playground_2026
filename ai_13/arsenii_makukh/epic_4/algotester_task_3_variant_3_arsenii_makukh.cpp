/*
Назва: Algotester Lab 3 variant 3
Автор: Макух Арсеній
Група: ШІ-13
*/

#include <iostream>
#include <string>

using namespace std;

int main () {
    string S;

    cin >> S;

    int count = 1;

    for (int i = 1; i < S.length(); i++) {
        if (S[i] == S[i - 1]) {
            count++;
        } else {
            cout << S[i - 1];

            if (count > 1) {
                cout << count;
            }

            count = 1;
        }
    }

    cout << S[S.length() - 1];

    if (count > 1) {
        cout << count;
    }

    cout << endl;

    return 0;
}