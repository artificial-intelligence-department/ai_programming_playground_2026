#include <iostream>
using namespace std;

// Критерій 12 - рекурсивна функція рахує кількість множників 5 у факторіалі.
int countZeros(int n) {
    if (n < 5) {
        return 0;
    }

    return n / 5 + countZeros(n / 5);
}

int main() {
    int n;
    cin >> n;

    // Критерій 13 - аргумент n передається параметру функції countZeros.
    int answer = countZeros(n);

    cout << answer << '\n';

    return 0;
}