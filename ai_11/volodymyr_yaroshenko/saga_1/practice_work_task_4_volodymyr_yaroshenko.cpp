#include <iostream>
using namespace std;

// [Вимога 12] Рекурсивна функція: n! = n * (n-1)!, виклик самої себе до n <= 1
// [Вимога 13] Параметр n отримує аргумент x при виклику з main
long long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int main() {
const int MAX_N = 20;
int x;
    // [Вимога 8] Цикл do while: повторює введення, поки число не коректне
do {
    cout << "Введіть ціле число від 0 до " << MAX_N << ": ";
    cin >> x;
} while (x < 0 || x > MAX_N);
cout << x << "! = " << factorial(x) << endl;
    return 0;
}