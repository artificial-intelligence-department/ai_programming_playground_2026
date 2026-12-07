#include <iostream>
#include <iomanip>
using namespace std;

const int N = 5; // вимога 4: цілочисельна константа, кількість рядків для виводу

int main(){
    cout << "Таблиця квадратів перших п'яти цілих позитивних непарних чисел" << endl;
    cout << "  Число  Квадрат" << endl;

    for(int i = 0; i < N; i++){ // вимога 10: цикл for
        int number = 2 * i + 1;
        int square = number * number;
        cout << setw(7) << number << setw(9) << square << endl;
    }

    return 0;
}
