#include <iostream>

using namespace std;

int main(){
    int sum = 0;
    int age, card, day;
    int discount = 0;
    int sums = 0;;
    cout << "Введіть суму у копійках: " << endl;
    cin >> sum;
    if(cin.fail() || sum < 0 || sum > 1000000){
        cout << "Помилка вводу." << endl;
    }
    cout << "Введіть ваш вік: " << endl;
    cin >> age;
    if(cin.fail() || age < 0 || age > 120){
        cout << "Помилка вводу." << endl;
    }
    cout << "Введіть 1 - якщо маєте картку лояльності та 0 - якщо ні" << endl;
    cin >> card;
    if(cin.fail() || card < 0 || card > 1){
        cout << "Помилка вводу." << endl;
    }
    cout << "Введіть день тижня: " << endl;
    cin >> day;
    if(cin.fail() || day <= 0 || day > 7){
        cout << "Помилка вводу." << endl;
    }
    if(age <= 12 && age > 60){
        discount =  (sum * 10) / 100;
        sums += discount;
    }
    else if( card == 1){
        discount = (sum * 3) / 100;
        sums += discount;
    }
    else if (sum >= 1000){
        discount = (sum * 2) / 100;
        sums += discount;
    }
    switch(day){
        case 6:{
            discount = (sum * 5) / 100;
            sums += discount;
            break;
        }
        case 7:{
            discount = (sum * 5) / 100;
            sums += discount;
            break;
        }
    }
    if(sums > ((sum * 15) / 100)){
        cout << "Знижка не може перевищувати 15%";
        return 1;
    }
    sum = sum - sums;
    cout << (sums * 100) / sum << endl;
    cout << sums << endl;
    cout << sum << endl;
    return 0;
}