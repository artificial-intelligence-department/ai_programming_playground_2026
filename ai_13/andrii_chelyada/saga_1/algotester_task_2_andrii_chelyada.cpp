// Цікава гра, Челяда Андрій, ШІ-13

#include <iostream>

using namespace std;

int main(){
    int n, m;
    //Вимога 15: використано оператори введення та виведення даних (cin, cout)
    cin >> n >> m;

    // ходів стільки ж скільки клітинок, якщо їх парна кількість то останній хід робить Dragon
    if((n * m) % 2 == 0){
        cout << "Dragon" << endl;
    }
    else{
        cout << "Imp" << endl;
    }

    return 0;
}
