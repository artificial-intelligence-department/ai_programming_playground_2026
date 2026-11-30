#include <iostream>
using namespace std;

int main() {
    const int maxPower = 10;
    // int: поточний степінь двійки
    int value = 1;
    cout << "Таблиця степенів двійки" << endl;
    for (int i = 0; i <= maxPower; i++) {
        cout << "2^" << i << " = " << value << endl;
        value = value * 2;
    }
    return 0;
}
