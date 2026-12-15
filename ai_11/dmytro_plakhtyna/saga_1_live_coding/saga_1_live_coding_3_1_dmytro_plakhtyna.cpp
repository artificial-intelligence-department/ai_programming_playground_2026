#include <iostream>
using namespace std;


int main() {
    int sum, age, card, day;
    int zhyzhka = 0;
    cin >> sum >> age >> card >> day;
    if (sum < 0 || sum > 1000000) {
        cout << "Некоректна сума" << endl;
        return 1;
    }
    if (age < 0 || age > 120) {
        cout << "Некоректний вік" << endl;
        return 1;
    }
    if (day < 1 || day > 7) {
        cout << "Такого дня тижня не існує" << endl;
        return 1;
    }
    if (card != 0 && card != 1) {
        cout << "Неправильний ввід";
        return 1;
    }
    if (age <= 12 || age > 60) {
        zhyzhka += 10;
    }
    switch(day) {
        case 6: zhyzhka += 5; break;
        case 7: zhyzhka += 5; break;
        default: break;
    }
    if (card == 1) {
        zhyzhka += 3;
    }
    if (sum >= 100000) {
        zhyzhka += 2;
    }
    if (zhyzhka > 15) {
        zhyzhka = 15;
    }
    int znsum = (sum * zhyzhka) /100;
    sum = sum - znsum;
    cout << zhyzhka << endl << znsum << endl << sum;
    
}