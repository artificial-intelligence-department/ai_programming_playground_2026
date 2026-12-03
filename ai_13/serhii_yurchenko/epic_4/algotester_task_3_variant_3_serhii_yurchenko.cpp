#include <cctype>
#include <iostream>

using namespace std;

void printRun(int symbol, int length) {
    cout << static_cast<char>(symbol);
    if (length > 1) {
        cout << length;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> ws;

    int previous = cin.get();
    if (previous == char_traits<char>::eof()) return 0;

    int length = 1;
    int symbol;
    while ((symbol = cin.get()) != char_traits<char>::eof() &&
           !isspace(symbol)) {
        if (symbol == previous) {
            ++length;
        } else {
            printRun(previous, length);
            previous = symbol;
            length = 1;
        }
    }
    printRun(previous, length);
    cout << '\n';
}
