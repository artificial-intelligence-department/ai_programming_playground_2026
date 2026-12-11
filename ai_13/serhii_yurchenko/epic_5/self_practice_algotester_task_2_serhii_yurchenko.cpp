// Self Practice 2. Дужкова інверсія.
#include <iostream>
#include <string>
using namespace std;

bool canInvert(const string &brackets) {
    const int n = brackets.size();
    if (n % 2 != 0) return false;

    const int MAX_LENGTH = 5000;
    int prefix[MAX_LENGTH + 1]; // Баланс префікса: ( додає 1, ) віднімає 1.
    prefix[0] = 0;
    for (int i = 0; i < n; ++i) {
        if (brackets[i] == '(') {
            prefix[i + 1] = prefix[i] + 1;
        } else {
            prefix[i + 1] = prefix[i] - 1;
        }
    }

    int suffixMin[MAX_LENGTH + 1]; // Найменший баланс після кожної позиції.
    suffixMin[n] = prefix[n];
    for (int i = n - 1; i >= 0; --i) {
        if (prefix[i] < suffixMin[i + 1]) {
            suffixMin[i] = prefix[i];
        } else {
            suffixMin[i] = suffixMin[i + 1];
        }
    }

    // Якщо рядок уже правильний, виправляти його не потрібно.
    if (prefix[n] == 0 && suffixMin[0] == 0) {
        return true;
    }

    for (int left = 0; left < n; ++left) {
        if (prefix[left] < 0) break;
        int balance = prefix[left];
        for (int right = left; right < n; ++right) {
            if (brackets[right] == '(') {
                --balance;
            } else {
                ++balance;
            }
            if (balance < 0) break;

            // Після правої межі баланси зміщуються на одну й ту саму величину.
            int shift = balance - prefix[right + 1];
            if (prefix[n] + shift == 0 && suffixMin[right + 1] + shift >= 0) {
                return true;
            }
        }
    }
    return false;
}

int main() {
    string brackets;
    if (cin >> brackets) {
        if (canInvert(brackets)) {
            cout << "possible\n";
        } else {
            cout << "impossible\n";
        }
    }
}
