// Всеукраїнська олімпіада
#include <iostream>
#include <string>
using namespace std;

// Вимога: власна структура даних (struct). Pair зберігає позиції відкриваючої та закриваючої дужок однієї пари.
struct Pair {
    int open;
    int close;
};

const int MAX = 100005;

// Вимога: одновимірний масив. openStack зберігає позиції відкритих дужок, pairs зберігає знайдені пари в порядку обчислення.
int openStack[MAX];
Pair pairs[MAX];

int main() {
    string s;
    cin >> s;

    // Вимога: вказівники. top вказує на першу вільну комірку стека, тому додавання й вилучення позиції виконується зсувом вказівника.
    int* top = openStack;
    int count = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') {
            *top = i + 1;
            top++;
        } else if (s[i] == ')') {
            top--;
            pairs[count].open = *top;
            pairs[count].close = i + 1;
            count++;
        }
    }

    cout << count << '\n';
    for (int i = 0; i < count; i++) {
        cout << pairs[i].open << " " << pairs[i].close << '\n';
    }
    return 0;
}