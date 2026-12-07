#include <iostream>

using namespace std;

bool canMakeSum(int n, int sevens);

int main() {
    int n;
    cin >> n;

    if (canMakeSum(n, 0)) {
        cout << "Yes\n";
    }
    else {
        cout << "No\n";
    }

    return 0;
}

// Критерій 12. Рекурсія перевіряє варіанти від нуля до трьох сімок.
bool canMakeSum(int n, int sevens) {
    if (n < 0) {
        return false;
    }
    if (n % 4 == 0) {
        return true;
    }
    if (sevens == 3) {
        return false;
    }

    return canMakeSum(n - 7, sevens + 1);
}
