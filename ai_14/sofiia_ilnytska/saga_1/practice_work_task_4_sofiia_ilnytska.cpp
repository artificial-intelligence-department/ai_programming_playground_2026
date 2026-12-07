#include <iostream>
using namespace std;
// Вимога 13: в коді використано параметри та аргументи функції	
long long factorial(int n) {
    long long factorial = 1;
    for (int i = 1; i <= n; i++) {
        factorial *= i;
    }
    return factorial;
}
int main() {
    int n;
    cout << "Введіть число, факторіал якого ви хочете обчислити: ";
    cin >> n;
    if (!(n >= 0 && n <= 20)) {
        cout << "Некоректне число!" << endl;
        return 0;
    }
    cout << n << "! = " << factorial(n) << endl; 
    return 0;
}