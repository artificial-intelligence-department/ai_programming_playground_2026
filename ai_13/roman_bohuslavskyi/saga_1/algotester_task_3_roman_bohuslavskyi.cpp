#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    cin >> n;

    int count[10] = {};

    // Критерій 9. Цикл while рахує цифри числа справа наліво.
    while (n > 0) {
        int digit = n % 10;
        count[digit]++;
        n /= 10;
    }

    string maximum;
    for (int digit = 9; digit >= 0; digit--) {
        for (int i = 0; i < count[digit]; i++) {
            maximum += char('0' + digit);
        }
    }

    int first = 1;
    while (count[first] == 0) {
        first++;
    }

    string minimum;
    minimum += char('0' + first);
    count[first]--;

    for (int digit = 0; digit <= 9; digit++) {
        for (int i = 0; i < count[digit]; i++) {
            minimum += char('0' + digit);
        }
    }

    cout << minimum << ' ' << maximum << '\n';

    return 0;
}
