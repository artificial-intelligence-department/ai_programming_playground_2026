#include <iostream>

using namespace std;

int main() {
    int sum;
    int age;
    int card;
    int day;

    cin >> sum >> age >> card >> day;

    if (sum > 1000000 || sum < 0) return 1;
    if (age > 120 || age < 0) return 1;
    if (day > 7 || age < 1) return 1;
    if (card != 0 && card != 1) return 1;

    int discount = 0;

    if (age <= 12 || age > 60) discount += 10;
    switch (day) 
    {
        case 6:
            discount += 5;
            break;
        case 7:
            discount += 5;
            break;
        default:
            break;
    }

    if (card == 1) discount += 3;

    if ((sum / 100) >= 1000) discount +=2;

    if (discount >= 15) discount = 15;

    int discount_sum = int((sum * discount) / 100);

    int new_sum = sum - discount_sum;

    cout << discount << endl;
    cout << discount_sum << endl;
    cout << new_sum << endl;

    return 0;
}