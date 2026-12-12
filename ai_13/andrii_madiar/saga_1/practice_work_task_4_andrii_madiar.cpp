#include <iostream>
using namespace std;
//критерій 12 і 13 рекурсивна функція передано значення
void sum(int count, int* res){
    if(count == 1){
        *res = 1;
        return;
    }
    sum(count-1, res);
    *res += count;
}
int main(){
    int S = 0, count = 0;
    //критерій 17 вказівник щоб через нього змінювати значення
    int* p = &S;
    cout << "Введіть кількість чисел що треба просумувати.\n";
    //критерій 9 цикл щоб ввести правильне значення 
    while(!(cin >> count) || count <= 0){
    cout << "Введіть ДОДАТНЄ число.\n";
    cin.clear();
    cin.ignore(1000, '\n');
    }
    sum(count, p);
    cout << "сума перших " << count << " елементів = " << S;
    return 0;
}