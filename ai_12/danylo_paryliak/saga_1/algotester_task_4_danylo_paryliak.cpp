#include <iostream>

using namespace std;

int main() {
    long long diameter, width, up_jaw, down_jaw;
    cin >> diameter >> width >> up_jaw >> down_jaw;

    // [Критерій 5] Умовні оператори та розгалуження: перевіряє умови проходження за розмірами.
    if (width >= diameter && up_jaw + down_jaw >= diameter) {
        cout << "Three times Sex on the Beach, please!\n";
    } else {
        cout << "Forget about the cocktails, man!\n";
    }

    return 0;
}