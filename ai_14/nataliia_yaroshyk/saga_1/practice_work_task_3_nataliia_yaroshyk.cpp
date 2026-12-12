#include <iostream>
#include <cmath>
using namespace std;

/* 13. В коді використано параметри та аргументи функції - 
параметр float t приймає вхідний час, а змінна t передається як аргумент при виклику
*/
int calcTime(float t){
    int min = (int)t;
    int sec = round((t - min) * 100);
    int totalSec = min * 60 + sec;
    cout << "Час: " << min << " хв " << sec << " сек = " << totalSec << " сек\n";
    return totalSec;
}

int main(){
    float l, t;
    /* 15. В коді використано оператори виведення та введення даних - 
    cout виводить підказки й результати, cin зчитує дані з клавіатури
    */
    cout << "Обчислення швидкості бігу.\n";
    
    cout << "Введіть довжину дистанції (метрів) > ";
    cin >> l;

    cout << "Введіть час (хвилин.секунд) > ";
    cin >> t;

    cout << "Дистанція: " << l << " м\n";
    int totalSec = calcTime(t);
    double speed = (l / totalSec) * 3.6;
    cout << "Швидкість бігу = " << speed << " км/год\n";


    cout << "\nОбчислення об'єму і площі поверхні кулі\n";
    const float pi = 3.141592;
    float r;
    
    cout << "Введіть радіус: ";
    cin >> r;

    double V = 3.0 / 4.0 * pi * pow(r, 3);
    double S = 4 * pi * pow(r, 2);

    cout << "V = " << V << "\n";
    cout << "S = " << S << "\n";
    
    return 0;
}