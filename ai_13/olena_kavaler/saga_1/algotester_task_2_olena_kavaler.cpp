
#include <iostream>
using namespace std;

// Вимога 12: рекурсивна функція, бо алгоритм Евкліда зручно записати через виклик самої себе
long long gcd(long long a, long long b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

int main() {
    long long n, b, y;
    cin >> n >> b >> y;
    if (n < 1 || b < 1 || y < 1) {
        cout << "Некоректні вхідні дані" << endl;
        return 0;
    }
    // Вимога 13: функція gcd отримує аргументи b та y у свої параметри a та b
    long long lcm = b / gcd(b, y) * y;
    long long answer = (n - 1) / b + (n - 1) / y - (n - 1) / lcm;
    cout << answer << endl;
    return 0;
}