#include <iostream>
#include <cmath>

using namespace std;

int main(){
    double num;

    cout << "Введіть число, для якого треба скласти таблицю множення: ";
    if(!(cin >> num)){cout << "Помилка. Некоректний ввід."; return 1;}
    if((num - int(num)) != 0){cout << "Помилка. Введіть ціле число"; return 1;}
    else{num = int(num);}

    cout << "Таблиця множення для числа " << num << endl;
    for(int i = 1; i <= 10; i++){
        cout << num << " * " << i << " = " << num*i << endl;
    }

    return 0;
}