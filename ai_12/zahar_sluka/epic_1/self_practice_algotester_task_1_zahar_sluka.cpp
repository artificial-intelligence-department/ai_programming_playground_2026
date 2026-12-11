#include <iostream>
using namespace std;

int main() {
int a, b;
    cin >> a >> b;
    if (a <= 0 || b <= 0) {
        cout << "Помилка: потрібно ввести два додатніх числа." << endl;
        return 1;
    }
    if (a >= 100 || b >= 100) {
        cout << "Помилка: числа не повинні перевищувати 100." << endl;
        return 1;
    }
    cout << a + b << endl;

    return 0;
}