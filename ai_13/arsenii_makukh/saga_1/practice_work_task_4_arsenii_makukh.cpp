// variant 4

#include <iostream>

using namespace std;

int main() {
    cout << "Число\tКвадрат" << endl;

    for (int i = 1; i <= 9; i += 2) {
        cout << i << "\t" << i * i << endl;
    }

    return 0;
}
