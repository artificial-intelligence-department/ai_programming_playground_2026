#include <iostream>
using namespace std;

int main() {
    long long sum;
    int age, card, day;

    if ( !(cin >> sum ) || cin.peek() != '\n' || sum > 1000000 || sum < 0) {
        cout << "Некорекне введення!" << endl;
        return 0;
    }
     if ( !(  cin >> age) || cin.peek() != '\n' || age > 120 || age < 0) {
        cout << "Некорекне введення!" << endl;
        return 0;
    }
     if ( !( cin >> card) || cin.peek() != '\n' || card != 1 || card != 0) {
        cout << "Некорекне введення!" << endl;
        return 0;
    }
    if ( !( cin >> day) || cin.peek() != '\n' || day > 1 || day < 0) {
        cout << "Некорекне введення!" << endl;
        return 0;
    }
   
    int percent1;
    if ( age <= 12 || age >= 60) {
       percent1 = (sum * 10) / 100;
    }
    int percent2;
    if ( day == 6 || day == 7) {
      percent2 = ( sum * 5) / 100;
    }
    int percent3;
    if ( card == 1 ) {
    percent3 = ( sum * 3) / 100;
    } else {
    percent3 == 0;
    }
    int percent4;
    if ( sum >= 1000) {
    percent4 = ( sum * 2) /100 ;
    }
    int sum_znizhok = percent1 + percent2 + percent3 + percent4;
    }
    switch( day % 7) {
        case 0:  percent =( sum * 5) / 100; break;
        case 1:  percent = ( sum * 5) / 100; break;
        case 2: percent = 0 ; break;
        case 3: percent = 0 ; break;
        case 4: percent = 0 ; break;
        case 5: percent = 0 ; break;
        case 6: percent = 0 ; break;
    }
cout << 
 cout << sum_znizhok << endl;
 return 0;
