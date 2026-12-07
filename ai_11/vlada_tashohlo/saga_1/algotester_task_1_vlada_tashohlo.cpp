
#include <iostream>
using namespace std;

// Рекурсія застосовує алгоритм Евкліда, доки остача не стане нулем.
int findGcd(int a, int b) {
    if (b == 0) return a;
    return findGcd(b, a % b);
}

int main() {
    int n;
    cin >> n;

    const int capacity = 1000000;
    // Одновимірні масиви зберігають значення та НСД кожного префікса.
    static int values[capacity];
    static int prefixGcd[capacity];
    int size = 0;

    // Цикл while обробляє по одній команді за ітерацію.
    while (n--) {
        char operation;
        cin >> operation;

        if (operation == '+') {
            int x;
            cin >> x;

            values[size] = x;
            prefixGcd[size] = (size == 0)
                ? values[size]
                : findGcd(prefixGcd[size - 1], values[size]);
            ++size;
        } else if (operation == '-') {
            --size;
        } else {
            cout << prefixGcd[size - 1] << '\n';
        }
    }

    return 0;
}
