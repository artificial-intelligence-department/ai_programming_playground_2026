#include <iostream>
using namespace std;

int main() {
    int sum;
    int age;
    bool card;
    int day;

    if(!(cin >> sum) ||  sum < 0 || sum > 1000000 ) {
        cout << "Некорекний ввід даних!" << endl;
        return 0;
    }
    if(!(cin >> age) ||  age < 0 || age > 120 ) {
        cout << "Некорекний ввід даних!" << endl;
        return 0;
    }
    if(!(cin >> card)) {
        cout << "Некорекний ввід даних!" << endl;
        return 0;
    }
    if(!(cin >> day) || day < 1 || day > 7 ) {
        cout << "Некорекний ввід даних!" << endl;
        return 0;
    }
    int overal_sale_vidsotki=0;
    int sale=0;
    if ( age <= 12 || age >= 60) {
        sale = (sum * 10) / 100;
        overal_sale_vidsotki += 10;
    }
     if ( card == 1 ) {
        sale = ( sum * 3 ) / 100;
     overal_sale_vidsotki += 3;
     } 
     if ( sum >= 100000 ) {
        sale = ( sum * 2) / 100;
    overal_sale_vidsotki += 2;
     }


     switch ( day ) {
        case 6:  overal_sale_vidsotki += 5; break;
        case 7:  overal_sale_vidsotki += 5; break;
        default: sale = 0;break;
     }
     
     if (overal_sale_vidsotki > 15) {
    overal_sale_vidsotki = 15;
}
     sale = (sum * overal_sale_vidsotki) / 100;
     int zi_znizhkou = sum-sale;
     cout <<  overal_sale_vidsotki << endl;
     cout << sale << endl;
     cout << zi_znizhkou << endl;

     return 0;
    
}