#include <iostream>
#include <cstdio>

using namespace std;

int main() {
    int sum, age, card, day;

    if (!(cin >> sum) || sum < 0 || sum > 1000000) return 1;
    if (!(cin >> age) || age < 0 || age > 120) return 1;
    cin >> card;
    if (card != 1 && card != 0) return 1;
    if (!(cin >> day) || day < 1 || day > 120) return 1;

    int percent = 0;
    if (age <= 12 || age > 60) percent += 10;

    switch (day) {
        case 6: percent += 5;
        break;
        case 7: percent += 5;
        break;
        default: break;
    }

    if (card == 1) percent += 3;
    if (sum >= 100000) percent += 2;
    if (percent > 15) percent = 15;

    cout << percent << endl;
    cout << sum*percent/100 << endl;
    cout << sum - sum*percent/100 << endl;
}