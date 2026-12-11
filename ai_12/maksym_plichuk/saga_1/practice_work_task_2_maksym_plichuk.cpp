#include <iostream>
using namespace std;

struct Point { //16. в коді використано свою структуру даних -- для об'єднання координат x та y однієї точки
    double x, y;
};

const int NUMBER_OF_POINTS = 10; //4. в коді використана як мінімум одна цілочисельна константа -- для задання сталої кількості точок

int main()
{
    Point point;
    int quad1 = 0, quad2 = 0, quad3 = 0, quad4 = 0, axis = 0; //1. в коді використана як мінімум одна цілочисельна змінна -- для підрахунку кількості точок у чверті
    for (int i = 0; i < NUMBER_OF_POINTS; i++) //10. в коді використаний for цикл -- для ініціалізації 10 точок
    {
        cout << "Введіть координати (x,y): ";
        cin >> point.x >> point.y;
        if (point.x > 0 && point.y > 0 ) {  //5. в коді використані умовні оператори та розгалуження -- щоб перевірити належність до чверті
            quad1++;
        }
        else if (point.x < 0 && point.y > 0 ) {
            quad2++;
        }
        else if (point.x < 0 && point.y < 0 ) {
            quad3++;
        }
        else if (point.x > 0 && point.y < 0 ) {
            quad4++;
        }
        else {
            axis++;
        }
    }

    int maxCount = quad1;
    if (quad2 > maxCount) {
        maxCount = quad2;
    }
    if (quad3 > maxCount) {
        maxCount = quad3;
    }
    if (quad4 > maxCount) {
        maxCount = quad4;
    }

    if (maxCount == 0)
    {
        cout << "Більшість координат знаходяться на осях: " << axis;
    }
    else {
        if (quad1 == maxCount){
            cout << "Перша чверть має найбільше точок: " << quad1 << endl;
        }
        if (quad2 == maxCount){
            cout << "Друга чверть має найбільше точок: " << quad2 << endl;
        }
        if (quad3 == maxCount){
            cout << "Третя чверть має найбільше точок: " << quad3 << endl;
        }
        if (quad4 == maxCount){
            cout << "Четверта чверть має найбільше точок: " << quad4 << endl;
        }
    }

    return 0;
}