#include <iostream>

using namespace std;

int main() {
    int sum;
    if (!(cin >> sum || sum < 0 || sum > 1000000)) return 0;
    int age;
    if (!(cin >> age || age < 0 || age > 120)) return 0;
    int card = 0;
    if (!(cin >> card || (card != 1 && card != 0))) return 0;
    int day;
    if (!(cin >> day || day < 0 || day > 7)) return 0;

    int discount = 0;
    if (age < 12 || age > 60) {
        discount += 10;
    }
    if (day == 6 || day == 7) {
        discount += 5;
    }
    if (card == 1) {
        discount += 3;
    }
    if ((sum / 60) >= 1000) {
        discount += 2;
    }

    if (discount > 15) {
        discount = 15;
    }
    cout << discount << endl;
    int sum_discount = sum * discount / 100;
    cout << sum_discount << endl;
    cout << sum - sum_discount << endl;
    return 0;
}