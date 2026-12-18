#include <iostream>
using namespace std;

int main () {

    long long sum;
    int age, card, day;

    if(!(cin >> sum) || sum<0 || sum>1000000) {
        cout << "Помилка!\n";
        return 1;
    }

    if(!(cin >> age) || age<0 || age>120) {
        cout << "Помилка!\n";
        return 1;
    }
    if(!(cin >> card) || (card != 1 && card != 0)) {
        cout << "Помилка!\n";
        return 1;
    }
    if(!(cin >> day) || day<1 || day>7) {
        cout << "Помилка!\n";
        return 1;
    }

    int skidka = 0;

    if (age <= 12 || age >= 60) skidka += 10;
    if (card == 1) skidka += 3;
    if (sum >= 100000) skidka += 2;
    switch (day) {
        case 6:
        case 7: 
            skidka += 5;
            break;

        default:
            break;
    }

    if (skidka > 15) skidka = 15;

    int howmanyskidka = (sum * skidka) / 100;
    int howmanypay = sum - howmanyskidka;

    cout << skidka << "\n" << howmanyskidka << "\n" << howmanypay << "\n";












    return 0;
}