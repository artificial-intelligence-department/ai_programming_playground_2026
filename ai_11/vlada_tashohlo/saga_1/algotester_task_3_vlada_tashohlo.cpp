#include <iostream>
#include <string>
using namespace std;

int main() {
    int m;
    string n;
    // Оператор >> зчитує основу та довге число як рядок.
    cin >> m >> n;

    int remainder = 0;
    for (int i = 0; i < (int)n.size(); ++i) {
        // Оператор % зберігає остачу суми цифр за модулем m - 1.
        remainder = (remainder + n[i] - '0') % (m - 1);
    }

    // Розгалуження if/else вибирає відповідь за значенням остачі.
    if (remainder == 0) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }

    return 0;
}
