#include <iostream>

using namespace std;

int main() {
    // Множник 7 наведено в методичці. Діапазон 1–10 обрано для таблиці.
    const int number = 7;
    const int lastFactor = 10;
    int factor = 1;

    // do-while виконує тіло для першого множника й перевіряє межу після виводу.
    do {
        cout << number << " * " << factor << " = " << number * factor << '\n';
        ++factor;
    } while (factor <= lastFactor);
}
