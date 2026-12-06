#include <iostream>
using namespace std;

/*
Завдання 6, Числа для малят
Група: ШІ-11
Автор: Щербак Орислав
*/

int main() {
    int n;
    cin >> n;
    int digits[10] = {0};
    int a;
    // Критерій 8: в коді використаний do while цикл
    do {
        digits[n % 10]++;
        n /= 10;
    } while (n > 0);
    // Критерій 11: в коді використано оператори break і continue
    for (int i = 1; i <= 9; i++) {
        if (digits[i] == 0) {
            continue;
        }
        a = i;
        cout << i;
        digits[i]--;
        break;
    }    
    for (int i = 0; i <= 9; i++) {
        for (int j = 0; j < digits[i]; j++) {
            cout << i;
        }
    }
    cout << " ";
    digits[a]++;
    for (int i = 9; i >= 0; i--) {
        for (int j = 0; j < digits[i]; j++) {
            cout << i;
        }
    }
    return 0;
}