#include <iostream>
using namespace std;

int main() {
int sum, age, card, day;
cin >> sum;
if(sum < 0 || sum > 1000000) return 0;
int sum_discount = 0;
if(sum >= 100000) sum_discount = 2;
cin >> age;
if(age < 0 || age > 120) return 0;
int age_discount = 0;
if (age < 13 || age > 60) age_discount = 10;
cin >> card;
if (card != 0 && card != 1) return 0;
int card_discount = 0;
if(card == 1) card_discount = 3;
cin >> day;
if (day < 0 || day > 7) return 0;
int day_discount = 0;
switch (day) {
    case 6 : case 7 : day_discount = 5; break;
    default : break;
}

int total_discount = sum_discount + age_discount + card_discount + day_discount;
if(total_discount > 15) total_discount = 15;

cout << total_discount << endl;

int new_sum = sum * total_discount / 100;

cout << new_sum << endl;

cout << sum - new_sum;


    return 0;
}