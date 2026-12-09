#include <iostream>
#include <cmath>
using namespace std;
int main(){
    double x = 0.3;
    const double h = 0.1;
    int count = 0; //1. в коді використана як мінімум одна цілочисельна змінна, кількість - ціле число
    double table[100][2]={}; //7. в коді використаний двовимірний масив, для збередження х та відповідних у
    int n =0;
    while(x<=5){  //9. в коді використаний while цикл, підрахунок у  діапазоні
        double y = cos(pow(x, 2))*exp(-x);
        table[n][0]=x;
        table[n][1]=y;
        n++;
        x+=h;
        if(y>=0) continue; // 11.2 в коді використано оператор continue, count++ виконується тільки якщо числа від'ємні
        count++;
    }
    cout<<"Функція y=cos(x^2)*e^-x набуває від'ємного значення "<<count<<" раз на проміжку х[0.3;5] з кроком h=0.1\n";
    return 0; 
}