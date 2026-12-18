#include <iostream>

using namespace std;

bool contains47(int number) {
    // База рекурсії: однієї цифри замало для пари 47.
    if (number < 10) {
        return false;
    }
    if (number % 100 == 47) {
        return true;
    }
    // Прибираємо останню цифру й перевіряємо наступну пару справа.
    return contains47(number / 10);
}

int main() {
    int ticket;
    if (cin >> ticket) {
        cout << (contains47(ticket) ? "YES" : "NO") << '\n';
    }
}
