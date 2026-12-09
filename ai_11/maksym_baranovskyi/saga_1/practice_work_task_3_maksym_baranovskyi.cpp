#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

int main(){
    // вимога 15: використано оператори виведення та введення даних, діалог з користувачем як у прикладі екрану з умови
    cout << "Обчислення швидкості бігу." << endl;
    cout << "Введіть 0, щоб завершити роботу програми" << endl;

    while(true){ // вимога 9: використано цикл while для отримання значення від користувача допоки distance != 0
        cout << "\nВведіть довжину дистанції (метрів) > ";
        float distance; // вимога 2: використано дійсну змінну для дистанції, часу та швидкості. у цьому випадку точності float достатньо
        if(!(cin >> distance)){
            cout << "Некоректне значення дистанції!" << endl;
            return 1;
        }

        if(distance == 0){
            break; // вимога 11: використано оператор break для завершення програми
        }

        cout << "Введіть час (хвилин.секунд) > ";
        float time;
        if(!(cin >> time)){
            cout << "Некоректне значення часу!" << endl;
            return 1;
        }

        int minutes = (int)time;
        int seconds = (int)round((time - minutes) * 100);

        if(distance < 0 || time <= 0 || seconds >= 60){
            cout << "Дистанція і час мають бути додатними, а секунд не може бути більше 59!" << endl;
            continue; // вимога 11: використано оператор continue, пропускаємо невалідне значення, просимо ввести ще раз
        }

        int totalSeconds = minutes * 60 + seconds;
        float speed = distance / totalSeconds * 3.6;

        cout << "Дистанція: " << distance << " м" << endl;
        cout << "Час: " << minutes << " хв " << seconds << " сек = " << totalSeconds << " сек" << endl;
        cout << "Швидкість бігу = " << fixed << setprecision(2) << speed << " км/год" << endl;
        cout << defaultfloat << setprecision(6); 
    }


    cout << "\nОбчислення опору електричного кола." << endl;

    double voltage, current;
    cout << "Напруга (В) > ";
    if(!(cin >> voltage)){
        cout << "Некоректне значення напруги!" << endl;
        return 1;
    }
    cout << "Сила струму (А) > ";
    if(!(cin >> current)){
        cout << "Некоректне значення сили струму!" << endl;
        return 1;
    }

    if(current == 0){
        cout << "Сила струму не може дорівнювати нулю!" << endl;
        return 1;
    }

    double resistance = voltage / current;
    cout << "Опір кола = " << fixed << setprecision(2) << resistance << " Ом" << endl;

    return 0;
}