#include <iostream>
using namespace std;

const int MAX_N = 100000;

long long sumEven(int n) {
    if (n == 0) {
        return 0;
    }
    return 2LL * n + sumEven(n - 1);
}

int main() {
    int n;
    cout << "Введіть кількість парних чисел n (1.." << MAX_N << ") > ";
    cin >> n;
    while (n < 1 || n > MAX_N) {
        cout << "Помилка. Введіть n від 1 до " << MAX_N << " > ";
        cin >> n;
    }
    cout << "Сума перших " << n << " парних чисел: " << sumEven(n) << endl;
    return 0;
}
