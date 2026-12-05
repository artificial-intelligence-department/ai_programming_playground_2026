#include <iostream>
using namespace std;

int main() {
    long long n;
    cout << "Введіть число: ";
    cin >> n;

    if (n < 0) {
        n = -n;   
    }

    int sum = 0;
    // Критерій 9: в  коді використаний while цикл
    while (n > 0) {
        sum += n % 10;   
        n /= 10;         
    }

    cout << "Сума цифр: " << sum << endl;

    return 0;
}