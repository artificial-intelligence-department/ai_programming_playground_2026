// variant 4

#include <iostream>

using namespace std;

int main() {
    cout << "Число\tКвадрат" << endl;

    for (int i = 1; i <= 9; i += 2) {    // 10. for: цикл по перших п'яти непарних числах (крок 2)
                                         // 1, 14. int: цілочисельна змінна-лічильник i; математична операція i * i
        cout << i << "\t" << i * i << endl;
    }

    return 0;
}
