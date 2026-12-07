#include <iostream>
#include <cstdio>
#include <cmath>

using namespace std;

int main(){
    int dist;
    float time; // виконаний критерій 2: дійсна змінна(float). time зберігає час у форматі хв.сек
    cout << "Введіть довжину дистанції(метрів) " << endl;
    cin >> dist; // виконаний критерів 15(ввід): оператор введення cin для отримання значення дистанції
    if(cin.fail() || dist <= 0){
        cout << "Помилка: довжина дистанції повинна бути додатним числом.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return 0;
    }
    cout << "Введіть час(хвилин.секунд)" << endl;
    cin >> time;
    if(cin.fail() || time <= 0){
        cout << "Помилка: час має бути додатним числом.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return 0;
    }
    if((time - (int)time) >= 0.60){
        cout << "Помилка: кількість секунд після хвилин повинна бути менше 60.\n" << endl;
        return 0;
    }
    int sec = (int)round((time - (int)time)*100);
    int min = (int)time;
    int time_s = min*60 + sec;
    float speed = ((float)dist / time_s)*3.6;

    printf("Дистанція: %d м\n", dist);
    printf("Час %d хв %d сек = %d сек\n", min, sec, time_s);
    printf("Швидкість бігу: %.2f км/год\n", speed);
    return 0;
}