#include <iostream>

using namespace std;

int main() {
    int x, announced;
    if (!(cin >> x >> announced)) {
        return 0;
    }

    // Перед коренем виходить 100*x*x. За умовою x >= 0, тому корінь
    // дорівнює 10*x, і після додавання 47 та віднімання 10*x лишається 47.
    const int expected = 47;
    cout << (announced == expected ? "Magic" : "Too much juice") << '\n';
}
