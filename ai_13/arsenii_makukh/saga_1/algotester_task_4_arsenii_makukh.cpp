// CAPS LOCK

#include <iostream>
#include <string>
#include <cctype>

using namespace std;

struct Keyboard {   // 16. власна структура даних: клавіатура зі станом Caps Lock і послідовністю натискань

    string keys;
    bool caps;
};

int main() {
    int n;
    Keyboard keyboard;
    keyboard.caps = false;

    if (!(cin >> n >> keyboard.keys) || n < 1 ||
        n > 1000 || int(keyboard.keys.length()) != n) {
        return 1;
    }

    int i = 0;

    do {    // 8. do while: цикл обробки натискань
        if (i == n) {
            break; // 11. break: вихід з циклу, коли всі натискання оброблено
        }

        char ch = keyboard.keys[i];
        i++;

        if (ch == '#') {
            keyboard.caps = !keyboard.caps;

            continue; // 11. continue: Caps Lock нічого не друкує, переходимо до наступного символу
        }

        if (keyboard.caps) {    // 5. умовний оператор: верхній регістр, якщо Caps Lock увімкнено
            ch = char(toupper(ch));
        }

        cout << ch;

    } while (true);

    cout << endl;

    return 0;
}
