
/* В умові задачі були помічені деякі неточності.
Тест кейс: 
    50000 40 0 7    

Зокрема є наступні умови:
    < 12 років - 10%
    > 1000 грн - 2%
    day == 7 or day == 6 - 5%

Згідно цього сумуємо знижки:
    2 + 5 = 7 (%) - знижка

У прикладі ж :
    знижка = 5 % і в результаті наступні знаечння відрізняються.

Аналогічно із прикладом 3.

*/

#include <iostream>

using namespace std;



int main(){
    const int mx = 15;

    int sum, age, card, day;
    cin >> sum >> age >> card >> day;

    if (sum < 0 || sum > 1000000) return 1;
    if (age < 0 || age > 120) return 1;
    if (day < 0 || day > 7) return 1;

    int p = 0;
    int c = 0;
    switch (day){
        case 6: case 7: p = 5; c+=5; break;
        default: p = 0; break; 
    }

    if (age <= 12 || age >= 60 ) {p = 10; c+= 10;}
    if (card == 1) {p = 3; c+=3;}
    if (sum >= 1000){ p = 2; c+= 2;}


    if (c > 15) c = mx;
    cout << c << endl;


    cout << (sum * c) / 100 << endl;
    cout << sum - ((sum * c) / 100) << endl;

    return 0;
}