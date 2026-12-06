// variant 22
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

//Вимога 12: використано рекурсивну функцію - рахує суму ряду, викликаючи себе для наступного члена
//Вимога 13: використано параметри та аргументи функції (i - номер члена, n - кількість членів)
double seriesSum(int i, int n){
    if(i == n){
        return 0;
    }
    int znam = 2 * i + 1;
    double term = 1.0 / znam;
    if(i % 2 == 0){
        return term + seriesSum(i + 1, n);
    }
    else{
        return -term + seriesSum(i + 1, n);
    }
}

int main(){
    //Вимога 1: використана цілочисельна змінна (int) - кількість членів ряду
    int n = 0;
    cout << "Введіть кількість членів ряду (від 1 до 100000): ";
    cin >> n;
    // більше 100000 не можна, бо рекурсія займає багато пам'яті
    if(n <= 0 || n > 100000){
        cout << "Кількість членів ряду має бути від 1 до 100000" << endl;
        return 0;
    }
    double sum = seriesSum(0, n);

    cout << fixed << setprecision(6) << "Сума ряду: " << sum << endl;
    cout << "π/4: " << M_PI_4 << endl;
    cout << "Різниця: " << fabs(sum - M_PI_4) << endl;

    return 0;
}
