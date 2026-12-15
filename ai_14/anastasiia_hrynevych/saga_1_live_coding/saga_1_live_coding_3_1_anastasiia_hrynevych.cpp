#include <iostream>

using namespace std;

int main()  {
    int sum, age, day, sale = 0;
    bool card;

    while (!(cin >> sum) || !(cin >> age) || !(cin >> card) || !(cin >> day) || sum < 0 || sum > 1000000 || age < 0 || age > 120 || day <= 0 || day > 7) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Неправильний ввід. Спробуйте ще раз:\n";
    }
    cin.ignore(100000, '\n');

    if (sum >= 100000) sale += 2;
    if (age <= 12 || age > 60) sale += 10;
    if (card) sale += 3;
    
    switch (day) {
        case 6: sale += 5; break;
        case 7: sale += 5; break;
        default: break;
    }

    if (sale > 15) sale = 15;

    int salesum = sum*sale/100;
    cout << sale << endl << salesum << endl << sum - salesum << endl;
}