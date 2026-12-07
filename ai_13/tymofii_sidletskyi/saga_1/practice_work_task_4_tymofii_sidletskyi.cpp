#include <iostream>
using namespace::std;

int main () {
    int a = 1;
    // Критерій 9 цикл while - для обрахування квадратів
    while (a) {
        cout << a << "^2 = " << a * a << endl;
        if (a >= 10) {
            // Критерій 11 оператори break і continue - для обмеження циклу
            break;
        } else {
            a++;
            continue;
        }
    }
    return 0;
}