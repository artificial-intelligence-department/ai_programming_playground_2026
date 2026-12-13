#include <iostream>

using namespace std;

int main() {
    cout << "Число\tКвадрат" << endl;

    //Критерій 1: в коді використана як мінімум одна цілочисельна змінна
    for (int i = 1; i <= 9; i += 2) {
        cout << i << "\t" << i * i << endl;
    }

    return 0;
}