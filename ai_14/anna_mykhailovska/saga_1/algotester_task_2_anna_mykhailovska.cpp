#include <iostream>
using namespace std;

//Критерій 12: рекурсивна функція перевіряє цифри числа через виклик самої себе
bool lucky(int n) {
    if (n < 10) {
        return n == 4 || n == 7;
    }

    if (n % 10 != 4 && n % 10 != 7) {
        return false;
    }

    return lucky(n / 10);
}

int main() {
    int a, b = 0;
    cin >> a;

    //Критерій 13: функція lucky отримує суму a + b як аргумент для перевірки
    while (!lucky(a + b)) {
        b++;
    }

    cout << b << endl;

    return 0;
}