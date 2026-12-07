// CAPS LOCK

#include <iostream>
#include <string>
#include <cctype>

using namespace std;

struct Keyboard {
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

    do {
        if (i == n) {
            break;
        }

        char ch = keyboard.keys[i];
        i++;

        if (ch == '#') {
            keyboard.caps = !keyboard.caps;

            continue;
        }

        if (keyboard.caps) {
            ch = char(toupper(ch));
        }

        cout << ch;

    } while (true);

    cout << endl;

    return 0;
}