/*
Практичне завдання 2, варіант 8
Зубак Тетяна
ШІ-12
*/
#include <cstdio>
#include <cmath>

using namespace std;

struct Point{double x, z, y;};                // 16. Своя структура даних(для об'єднання координати x, z, y в один об'єкт)
const double st = 1.0;
const double en = 4.0;
const double hx = 0.5;

int main(){
    Point point;
    point.x = st;
    do{                                      // 8. Цикл do while(для покрокового обчислення та виведення значень функцій на заданому відрізку з кроком hx)
        point.z = pow(point.x, 3) + fabs(point.x);
        point.y = point.z * pow(sin(2 + point.x), 2)/(2 + point.x);
        printf("x = %.4lf   z = %.4lf   y = %.4lf\n", point.x, point.z, point.y);
        point.x += hx;
    } 
    while(point.x <= en);
    return 0;
}