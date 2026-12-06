#include <iostream>
using namespace std;
int main(){
    cout << "Задача на вартість поїздки:\n";
    double range, usage, price, money;
    //критерій 8 цикл do while бо треба зробити мінімум одну дію а потім перевіряти умови
    do{
    cout << "Відстань до дачі (км): ";
    cin >> range;
    cout << "Витрата бензину (літрів на 100 км пробігу): ";
    cin >> usage;
    cout << "Ціна літра бензину (грн./л): ";
    cin >> price;
    if(cin.fail() || range < 0 || usage <= 0 || price <= 0){
        cout << "Введіть невід'ємне значення для відстані та додатнє для витрати та ціни.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        range = -1;
    }
    }while(range < 0 || usage <= 0 || price <= 0);
    money = 2 * (range * usage / 100) * price;
    cout << "Поїздка на дачу і назад обійдеться в " << money << " грн.\n";

    cout << "Задача на силу струму в електричному колі:\n";
    double U, R, I;
    do{
    cout << "Напруга(Вольт): ";
    cin >> U;
    cout << "Опір(Ом): ";
    cin >> R;
    if(cin.fail() || U < 0 || R <= 0){
        cout << "Введіть невід'ємні значення напруги і додатнє значення опору(ділити на 0 не можна).\n";
        cin.clear();
        cin.ignore(1000, '\n');
        R = -1;
    }
    }while(U < 0 || R <= 0);
    I = U / R;
    cout << "Сила струму в колі: " << I << " ампер.\n";
    return 0;
}