#include <iostream>

using namespace std;

int main() {
    int zenyk, marichka;
    if (!(cin >> zenyk >> marichka)) {
        return 0;
    }

    // Кількість деталей дорівнює часу складання в хвилинах.
    if (zenyk < marichka) {
        cout << "Zenyk\n";
    } else if (zenyk > marichka) {
        cout << "Marichka\n";
    } else {
        cout << "Draw\n";
    }
}
