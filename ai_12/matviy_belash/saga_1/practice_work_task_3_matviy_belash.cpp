#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double speedKmh(double distance, int seconds){// Критерій 13: функція з параметрами, обчислює швидкість у км/год
    return distance / seconds * 3.6;
}

int main(){
    
    float time_k; // Критерій 2: змінна float - час у форматі хвилини.секунди
    int minutes, seconds, totalSeconds; // Критерій 1: цілочисельні змінні - хвилини, секунди, загальний час
    double distance;

    cout << "Обчислення швидкості бігу." << endl;
    cout << "Введіть довжину дистанції (метрів) > "; 
    cin >> distance;
    cout << "Введіть час (хвилин.секунд) > ";
    cin >> time_k;

    minutes = (int)time_k;
    seconds = (int)round((time_k - minutes) * 100);
    totalSeconds = minutes * 60 + seconds;

    
    if(totalSeconds > 0){
        cout << "Дистанція: " << distance << " м" << endl;
        cout << "Часи " << minutes << " хв " << seconds << " сек = " << totalSeconds << " сек" << endl;
        cout << fixed << setprecision(2);
        cout << "Швидкість бігу = " << speedKmh(distance, totalSeconds) << " км/година" << endl;
    }else{
        cout << "Час має бути більшим за нуль" << endl;
    }
    cout << endl << "Обчислення опору електричного кола за відомими значеннями напруги та сили струму." << endl;
    double U, I;
    cout << "Введіть напругу (В) > "; // Критерій 15: оператори виведення та введеня 
    cin >> U;
    cout << "Введіть силу струму (А) > ";
    cin >> I;
    if(I != 0){
        cout << "R = " << U / I << " Ом" << endl;
    }else{
        cout << "Сила струму не може дорівнювати нулю" << endl;
    }
    return 0;
}