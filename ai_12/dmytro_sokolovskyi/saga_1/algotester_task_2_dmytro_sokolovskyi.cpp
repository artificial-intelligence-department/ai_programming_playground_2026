#include <iostream>
using namespace std;

const int MIN_NUM = 2; // Критерій 4: цілочисельна константа (найменше допустиме число)

int main() {
    long long s; // Критерій 1: цілочисельна змінна
    cin >> s;    // Критерій 15: оператор введення даних

    long long ans = 0;

    // Критерій 5: умовні оператори та розгалуження
    if (s % 2 == 0) {
        ans = s / MIN_NUM; // Критерій 14: математична операція ділення
    } else if (s < 9) {
        ans = 1;
    } else if (s == 9) {
        ans = 3;
    } else {
        ans = (s - 5) / MIN_NUM;
    }
    cout << ans << "\n"; // Критерій 15: оператор виведення даних
    return 0;
}