#include <iostream>
using namespace std;

void generate(int remaining) {
    if (remaining == 0)
        return;

    cout << (remaining % 2 == 0 ? 7 : 4);

    generate(remaining - 1); // Критерій 12: рекурсія
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    generate(n > 1 ? 2 : 1);
    cout << '\n';

    return 0;
}