#include <iostream>
#include <iomanip>

using namespace std;

    //Пункт №13 - використано параметри та аргументи функції для обчислення суми ряду 
double Sum(int n){
    double sum = 0;
    int i = 1;
    //Пункт №9 - використано цикл while для обмеження обходу n разів
    while(i <= n){
        sum += 1.0 / i;
        i++;
    }
    return sum;
}

int main(){
//Пункт №1 - використано одну цілочисельну змінну
 int n;
 cout << "Введіть кількість членів ряду: " << endl;
 cin >> n;
 if( n <= 0 ){
    cout << "Кількість повинна бути додатньою" << endl;
    return 1;
}
cout << "Сума ряду: " << fixed << setprecision(4) << Sum(n) << endl;
return 0;
}