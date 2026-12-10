#include <iostream>
using namespace std;

/*
Завдання 7, Зроби щасливим
Група: ШІ-11
Автор: Щербак Орислав
*/

// Критерій 12: в коді використано рекурсивну функцію 
bool isLucky(int n) {
    if (n == 0) {
        return false;
    }
    int digit = n % 10;
    if (digit != 4 && digit != 7) {
        return false;
    }
    if (n < 10) {
        return true;
    }
    return isLucky(n / 10);
}

int main() {
    int a;
    cin >> a;
    int b = 0;
    // Критерій 9: в коді використаний while цикл
    while (!isLucky(a + b)) {
        b++;
    }
    cout << b << endl;
    return 0;
}