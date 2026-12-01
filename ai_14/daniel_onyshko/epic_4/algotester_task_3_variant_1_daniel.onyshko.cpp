// Algotester Lab 3v1
// Онишко Даніель, ШІ-14



#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;               // кількість рядків

    int rituals = 0;
    bool insideDamage = false;   // чи стоїть попередній символ у  '#'
    char symbol;

    while (cin.get(symbol)) {
        if (symbol == '#') {
            if (!insideDamage)   // почалась нова група пошкоджених букв
                rituals++;
            insideDamage = true;
        } else {
            insideDamage = false;
        }
    }

    cout << rituals << "\n";
    return 0;
}