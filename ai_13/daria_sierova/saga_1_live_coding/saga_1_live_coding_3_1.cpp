// відсоток знижки
//сума знижки в копійках
//сума до оплати в копійках

#include <iostream>
using namespace std;

int main(){
    int sum, age, card;
    int day;

    cin >> sum;
    if(cin.fail() || sum < 0 || sum > 1000000) return 0;

    cin >> age;
    if(cin.fail() || age < 0 || age > 120) return 0;

    cin >> card;
    if(cin.fail() || card != 0 && card !=1) return 0;

    cin >> day;
    if(cin.fail() || day < 1 || day > 7) return 0;

    int discount = 0;
    switch (day){
        case 1: discount = 0; break;
        case 2: discount = 0; break;
        case 3: discount = 0; break;
        case 4: discount = 0; break;
        case 5: discount = 0; break;
        case 6: discount += 5;break;
        case 7: discount += 5;break;
    } 

    if(age <= 12 || age >= 60){
        discount += 10;
    }

    if(card == 1) {
        discount += 3;
    }

    if (sum >= 1000){
        discount += 2;
    }

    if(discount > 15) discount = 15;

    cout << discount << endl; //тесткейс 4 знижка: 2+5 = 7(2 за суму>1000 та 5 за день тижня)

    int disck = (sum * discount) / 100;

    cout << disck << endl;

    int oplata = (sum * (100 - discount)) / 100;
    cout << oplata << endl; 


    return 0;
}