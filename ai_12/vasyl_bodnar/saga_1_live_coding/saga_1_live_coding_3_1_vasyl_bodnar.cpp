#include <iostream>
#include <cstdio>

using namespace std;

int main(){
    int sum_before, sum_after, sum_sale, age, day, sale = 0;
    bool card;

    printf("Через пробіл введіть суму покупки у копійках, ваш вік(роки), наявність карти лояльності(1 - так, 0 - ні), день тижня(1 - понеділок, 7 - неділя): ");
    cin >> sum_before;
    if(sum_before < 0 || sum_before > 1000000){
        printf("Помилка: сума покупки поза лімітом від 0 до 1000000.\n");
        return 0;
    }
    if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        printf("Помилка: неправильний ввід суми.\n");
        return 0;
    }
    cin >> age;
    if(age < 0 || age > 120){
        printf("Помилка: вік покупця поза лімітом від 0 до 120.\n");
        return 0;
    }
    if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        printf("Помилка: неправильний ввід віку.\n");
        return 0;
    }
    cin >> card;
    if( card != 0 && card != 1){
        printf("Помилка: потрібно вводити лише 0 або 1..\n");
        return 0;
    }
    if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        printf("Помилка: неправильний ввід наявності карти лояльності.\n");
        return 0;
    }
    cin >> day;
    if(day < 1 || day > 7){
        printf("Помилка: день тижня поза лімітом від 1 до 7.\n");
        return 0;
    }
    if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        printf("Помилка: неправильний ввід дня тижня.\n");
        return 0;
    }

    if(age <= 12 || age >= 60){
        sale += 10;
    }
    if(card == 1){
        sale += 3;
    }
    if(sum_before >= 100000){
        sale += 2;
    }
    switch(day){
        case 6:{
            sale += 5;
            break;
        }
        case 7:{
            sale += 5;
            break;
        }
        default: break;
    }
    if(sale > 15){
        sale = 15;
    }
    
    sum_sale = sum_before * sale / 100;
    sum_after = sum_before - sum_sale;

    printf("Загальний відсоток знижки: %d\n", sale);
    printf("Сума знижки в копійках: %d\n", sum_sale);
    printf("Сума до оплати: %d\n", sum_after);
}