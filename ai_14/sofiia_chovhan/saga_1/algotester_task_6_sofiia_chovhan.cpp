/*Saga 1 Al Task 6 Числа для малят
Sofiia Chovhan AI-14 */
#include <iostream>
using namespace std;

int main() {
    long long n;
    cin >> n;

    int digits[10] = {};
//використаний do while цикл
    do {
        digits[n % 10]++;
        n /= 10;
    } while (n > 0);

    long long minimum = 0;
    long long maximum = 0;

    int copy[10];

    for (int i = 0; i < 10; i++) {
        copy[i] = digits[i];
    }

    for (int i = 1; i < 10; i++) {
        if (digits[i] > 0) {
            minimum = i;
            digits[i]--;
            //використано оператори break і continue
            break;
        }
    }

    for (int i = 0; i < 10; i++) {
        if (digits[i] == 0) {
            //використано оператори break і continue
            continue;
        }
//використаний while цикл
        while (digits[i] > 0) {
            minimum = minimum * 10 + i;
            digits[i]--;
        }
    }

    for (int i = 9; i >= 0; i--) {
        while (copy[i] > 0) {
            maximum = maximum * 10 + i;
            copy[i]--;
        }
    }

    cout << minimum << " " << maximum << endl;

    return 0;
}