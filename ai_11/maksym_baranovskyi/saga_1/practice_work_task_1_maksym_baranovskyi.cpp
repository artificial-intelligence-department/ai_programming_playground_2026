#include <iostream>
#include <cmath>
using namespace std;

const double PI = acos(-1.0);

struct Numbers{ // вимога 16: структура даних, що об'єднує три змінні в один об'єкт
    double x;
    double y;
    double z;
};

double calculateB(double z){ // вимога 13: функція з параметром z для обчислення значення b
    return 1 + pow(z, 2) / (3 + pow(z, 2) / 5);
}

double calculateA(double x, double y, double b){
    // вимога 3: дійсні змінні з подвійною точністю для проміжних результатів з тригонометрією
    double numerator = 2 * cos(x - PI / 6) * b;
    double denominator = 0.5 + pow(sin(y), 2);
    return numerator / denominator;
}

int main(){

    int choice;
    Numbers numbers;

    cout << "1 - використати значення з умови\n2 - ввести свої значення x, y, z" << endl;
    // вимога 8: використано цикл do while, меню показується хоча б раз і повторюється, поки вибір некоректний
    do{
        cout << "Введіть свій вибір: " << endl;
        cin >> choice;

    } while(choice != 1 && choice != 2);

    if(choice == 2){
        cout << "x = ";
        if(!(cin >> numbers.x)){
            cout << "Некоректне значення x!" << endl;
            return 1;
        }
        cout << "y = ";
        if(!(cin >> numbers.y)){
            cout << "Некоректне значення y!" << endl;
            return 1;
        }
        cout << "z = ";
        if(!(cin >> numbers.z)){
            cout << "Некоректне значення z!" << endl;
            return 1;
        }
    }
    else{
        numbers = {1.45, -1.22, 3.5};
    }

    double b = calculateB(numbers.z);
    double a = calculateA(numbers.x, numbers.y, b);
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;

    return 0;
}
