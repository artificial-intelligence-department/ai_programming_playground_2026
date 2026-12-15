#include <iostream>
using namespace std;

int main(){
    int sum;
    int age;
    int card;
    int day;

    if(!(cin >> sum) || sum < 0 || sum > 1000000){
        cout << "Помилка. Сума має бути в межах від 0 до 1000000 копійок" << endl;
        return 1;
    }
    if(!(cin >> age) || age < 0 || age > 120){
        cout << "Помилка. Вік має бути в межах від 0 до 120 років" << endl;
        return 1;
    }
    if(!(cin >> card) || card != 1 && card !=0){
        cout << "Помилка. Введіть 1, якщо ви власник картки і 0, якщо ні" << endl;
        return 1;
    }
     if(!(cin >> day) || day < 1 || day > 7){
        cout << "Помилка. Введіть день тижня(від 1 до 7)" << endl;
        return 1;
    }

    int discount = 0;

    if(age <= 12 || age >= 60){
        discount += 10;
    }
    
    if(card == 1){
        discount += 3;
    }
    if(sum >= 100000){
        discount += 2;
    }

    switch(day){
        case 6:{
        discount += 5;
        break;
        }
        case 7:{
        discount += 5;
        break;
        }
        default: {
        break;
        }
    
    }
     if(discount > 15){
        discount = 15;
    }

    cout << discount << endl;

    int kop = 0;
    kop = (sum * discount) / 100;
    cout << kop << endl;

    int sumDiscount = sum - kop;

    cout << sumDiscount << endl;

    return 0;

}